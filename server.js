require('dotenv').config();
const express = require('express');
const cors = require('cors');
const mysql = require('mysql2/promise');

const app = express();
app.use(cors());
app.use(express.json());

const pool = mysql.createPool({
  host: process.env.DB_HOST || 'localhost',
  user: process.env.DB_USER || 'root',
  password: process.env.DB_PASSWORD || '',
  database: process.env.DB_NAME || 'ultimate_drive_world',
  waitForConnections: true,
  connectionLimit: 10
});

// Get or create player profile + garage
app.post('/api/player/login', async (req, res) => {
  const { eosAccountId, username } = req.body;
  if (!eosAccountId) return res.status(400).json({ error: 'eosAccountId required' });

  const conn = await pool.getConnection();
  try {
    await conn.beginTransaction();
    let [rows] = await conn.query('SELECT * FROM players WHERE eos_account_id = ?', [eosAccountId]);
    let player = rows[0];

    if (!player) {
      const [result] = await conn.query(
        'INSERT INTO players (eos_account_id, username) VALUES (?, ?)',
        [eosAccountId, username || 'Driver']
      );
      await conn.query(
        'INSERT INTO player_garage (player_id, vehicle_id) VALUES (?, ?)',
        [result.insertId, 'sedan']
      );
      [rows] = await conn.query('SELECT * FROM players WHERE id = ?', [result.insertId]);
      player = rows[0];
    }

    const [garage] = await conn.query('SELECT * FROM player_garage WHERE player_id = ?', [player.id]);
    await conn.commit();
    res.json({ player, garage });
  } catch (err) {
    await conn.rollback();
    res.status(500).json({ error: err.message });
  } finally {
    conn.release();
  }
});

// Purchase vehicle transactionally
app.post('/api/garage/buy', async (req, res) => {
  const { playerId, vehicleId, price } = req.body;
  const conn = await pool.getConnection();
  try {
    await conn.beginTransaction();
    const [[player]] = await conn.query('SELECT * FROM players WHERE id = ? FOR UPDATE', [playerId]);
    if (!player || player.money < price) {
      await conn.rollback();
      return res.status(400).json({ error: 'Insufficient funds' });
    }

    await conn.query('UPDATE players SET money = money - ?, selected_vehicle_id = ? WHERE id = ?', [
      price,
      vehicleId,
      playerId
    ]);
    await conn.query(
      'INSERT INTO player_garage (player_id, vehicle_id) VALUES (?, ?) ON DUPLICATE KEY UPDATE vehicle_id = vehicle_id',
      [playerId, vehicleId]
    );
    await conn.commit();
    res.json({ success: true, remainingMoney: player.money - price });
  } catch (err) {
    await conn.rollback();
    res.status(500).json({ error: err.message });
  } finally {
    conn.release();
  }
});

// Save tuning & paint
app.post('/api/garage/tune', async (req, res) => {
  const { playerId, vehicleId, paintHex, engineStage, tireCompound, bodyKit, cost } = req.body;
  const conn = await pool.getConnection();
  try {
    await conn.beginTransaction();
    if (cost > 0) {
      const [[player]] = await conn.query('SELECT money FROM players WHERE id = ? FOR UPDATE', [playerId]);
      if (!player || player.money < cost) {
        await conn.rollback();
        return res.status(400).json({ error: 'Insufficient funds' });
      }
      await conn.query('UPDATE players SET money = money - ? WHERE id = ?', [cost, playerId]);
    }

    await conn.query(
      `UPDATE player_garage
       SET paint_hex = ?, engine_stage = ?, tire_compound = ?, body_kit = ?
       WHERE player_id = ? AND vehicle_id = ?`,
      [paintHex, engineStage, tireCompound, bodyKit, playerId, vehicleId]
    );
    await conn.commit();
    res.json({ success: true });
  } catch (err) {
    await conn.rollback();
    res.status(500).json({ error: err.message });
  } finally {
    conn.release();
  }
});

// Award mission completion cash & XP
app.post('/api/missions/complete', async (req, res) => {
  const { playerId, missionType, cashReward, xpReward } = req.body;
  const conn = await pool.getConnection();
  try {
    await conn.beginTransaction();
    const [[player]] = await conn.query('SELECT * FROM players WHERE id = ? FOR UPDATE', [playerId]);
    if (!player) {
      await conn.rollback();
      return res.status(404).json({ error: 'Player not found' });
    }

    let newXp = player.xp + xpReward;
    let newLevel = player.level;
    while (newLevel < 50 && newXp >= 400 + newLevel * 150) {
      newXp -= 400 + newLevel * 150;
      newLevel += 1;
    }

    await conn.query('UPDATE players SET money = money + ?, xp = ?, level = ? WHERE id = ?', [
      cashReward,
      newXp,
      newLevel,
      playerId
    ]);
    await conn.query(
      'INSERT INTO mission_logs (player_id, mission_type, cash_reward, xp_reward) VALUES (?, ?, ?, ?)',
      [playerId, missionType, cashReward, xpReward]
    );
    await conn.commit();
    res.json({ money: player.money + cashReward, level: newLevel, xp: newXp });
  } catch (err) {
    await conn.rollback();
    res.status(500).json({ error: err.message });
  } finally {
    conn.release();
  }
});

const PORT = process.env.PORT || 4000;
app.listen(PORT, () => console.log(`Ultimate Drive World API listening on port ${PORT}`));

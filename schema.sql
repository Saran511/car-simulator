CREATE DATABASE IF NOT EXISTS ultimate_drive_world;
USE ultimate_drive_world;

CREATE TABLE IF NOT EXISTS players (
  id INT AUTO_INCREMENT PRIMARY KEY,
  eos_account_id VARCHAR(128) UNIQUE NOT NULL,
  username VARCHAR(64) NOT NULL,
  money BIGINT NOT NULL DEFAULT 15000,
  level INT NOT NULL DEFAULT 1,
  xp INT NOT NULL DEFAULT 0,
  selected_vehicle_id VARCHAR(32) NOT NULL DEFAULT 'sedan',
  created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

CREATE TABLE IF NOT EXISTS player_garage (
  id INT AUTO_INCREMENT PRIMARY KEY,
  player_id INT NOT NULL,
  vehicle_id VARCHAR(32) NOT NULL,
  paint_hex VARCHAR(16) NOT NULL DEFAULT '#38bdf8',
  engine_stage INT NOT NULL DEFAULT 1,
  tire_compound INT NOT NULL DEFAULT 0,
  body_kit INT NOT NULL DEFAULT 0,
  UNIQUE KEY uniq_player_vehicle (player_id, vehicle_id),
  FOREIGN KEY (player_id) REFERENCES players(id) ON DELETE CASCADE
);

CREATE TABLE IF NOT EXISTS mission_logs (
  id INT AUTO_INCREMENT PRIMARY KEY,
  player_id INT NOT NULL,
  mission_type VARCHAR(32) NOT NULL,
  cash_reward INT NOT NULL,
  xp_reward INT NOT NULL,
  completed_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
  FOREIGN KEY (player_id) REFERENCES players(id) ON DELETE CASCADE
);

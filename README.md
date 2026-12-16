# Ultimate Drive World — Full-Stack Starter Bundle

This archive contains the complete starter architecture for **Ultimate Drive World**:

1. **Unreal Engine 5 Project & C++ Source (`UltimateDriveWorld.uproject`, `Config/`, `Source/`)**
   - `AUDWVehiclePawn`: Chaos Wheeled Vehicle with live torque curve scaling (`EngineStage 1..5`), paint, tire, and body-kit hooks.
   - `AUDWPlayerCharacter`: On-foot character controller with seamless `Possess` / `UnPossess` vehicle enter & exit.
   - `UDWGarageViewModel`: CommonUI / MVVM observable ViewModel for cash, paint swatches, and upgrades.
   - `DefaultEngine.ini`: Configured for Lumen GI/Reflections, Hardware Ray Tracing, Nanite proxy culling, Volumetric Fog, and Chaos physics prediction.
2. **Node.js + Express + MySQL Backend (`backend/`)**
   - `schema.sql`: Relational schema for `players`, `player_garage`, and `mission_logs`.
   - `server.js`: Transactional REST endpoints (`/api/player/login`, `/api/garage/buy`, `/api/garage/tune`, `/api/missions/complete`).
3. **Playable 3D Web Prototype (`web-prototype/index.html`)**
   - Open directly in any modern browser to test the 10 km² 4-zone map, 11 launch vehicles, garage upgrades, day/night & weather cycles, and missions immediately.

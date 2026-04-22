# VisionViewer Rebuild — Premium Betting Terminal

This project is a complete, modern reconstruction of the VisionViewer virtual sports betting system. It was reverse engineered from the original proprietary binary and configuration files to create a web-based betting terminal that mirrors the original mechanics with a premium, high-end UI.

## 🚀 Getting Started

1. **Prerequisites**: Ensure you have Python 3.x installed.
2. **Launch**: Double-click `Run.bat` in the root folder.
3. **View**: The terminal will automatically open in your default browser at `http://localhost:8000`.

## 📂 Project Structure

- **`backend/`**: Python-based game engine and REST API.
  - `cfg_parser.py`: Handles the proprietary `.cfg` data format.
  - `game_engine.py`: Manages the event lifecycle (Upcoming → Bets Closed → Live → Result).
  - `server.py`: Serves the frontend and the data API.
- **`frontend/`**: Vanilla HTML5, CSS3, and JavaScript UI.
  - `index.html`: Main display shell.
  - `style.css`: Premium dark terminal theme with animations.
  - `app.js`: Core frontend logic, polling, and state management.
  - `lang.js`: Multi-language string support.
- **`config/`**: System configuration files.
  - `Language.cfg`: UI text strings in multiple languages.
- **`Demo/`**: Event and result data files parsed by the engine.

## 🛠 Features

- **Real-time Game Loop**: A 60-second cycle for each event, including betting windows, live match simulation, and result display.
- **Dynamic Odds**: Parsed directly from the original demo data files.
- **Premium UI**: Dark-themed sports terminal aesthetic with responsive countdown rings, goal flashes, and scrolling tickers.
- **Language Support**: Uses the original `Language.cfg` schema to allow for easy localization.
- **REST API**: Decoupled architecture allowing for future expansion or alternative frontends.

## 🔬 Reverse Engineering Notes

The system uses a custom recursive descent parser to interpret the proprietary block-based `.cfg` files. The game state machine was derived from observing the original Unity-based client's behavior and the documentation found in `VisionEngine_Online.txt`.

---
*Built for production-like demonstration.*

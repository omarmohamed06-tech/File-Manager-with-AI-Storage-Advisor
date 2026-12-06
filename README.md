# File-Manager-with-AI-Storage-Advisor
Operating Systems project using C++ and Qt with AI Storage Advisor.

A desktop file manager built with **C++ and Qt Widgets** for an Operating Systems course project. It performs real file-system operations and adds an **AI Storage Advisor** that analyzes folder usage and recommends how to free up space.

## Features

### File Manager
- Browse directories, go up a level, and refresh
- Search by name in the current directory
- Create files and folders
- Open files
- Rename files and folders
- Copy regular files
- Delete files and empty folders (with confirmation)
- View properties (size, modified date)
- Built-in text editor for UTF-8 `.txt`, `.cpp`, `.h`, `.csv`, `.log`, `.md` files up to 1 MB

### AI Storage Advisor
- Scans the current folder and all subfolders (skips symbolic links, never reads file contents)
- Shows total size and a breakdown by four categories (based on file extension)
- Draws a chart with `QPainter` (Qt Charts is not required)
- Lists the largest files (up to three)
- Gives **local recommendations** instantly, with no internet or API key
- Optional **AI recommendations** via the OpenAI API, enabled by a checkbox
- Cancel a long scan at any time, or press **Analyze Again** to refresh
- Never changes or deletes files

> **Privacy:** only storage statistics are sent to OpenAI. Folder paths, file names, and file contents are never sent.

## Tech Stack

| Component | Details |
|---|---|
| Language | C++ |
| GUI | Qt Widgets (Qt 5.15 or Qt 6) |
| Networking | Qt Network (HTTPS, Chat Completions API) |
| Build | qmake (`FileManager.pro`) or CMake (`CMakeLists.txt`) |

## Project Structure

```
├── main.cpp                 # Starts the application
├── filemanager.h / .cpp     # Main window and file operations
├── storageadvisor.h / .cpp  # Scanner, classification, chart, advisor dialog
├── aiapiclient.h / .cpp     # HTTPS requests and JSON handling
├── resources.qrc            # Embedded logo, header, and icons
├── assets/                  # PNG images
├── FileManager.pro          # qmake project
└── CMakeLists.txt           # CMake project
```

## Getting Started

1. Clone or download the repository.
2. Open `FileManager.pro` (or `CMakeLists.txt`) in **Qt Creator**.
3. Select an installed **Desktop Qt kit** (Qt 5.15 or Qt 6).
4. Configure the project, then press **Ctrl+R** to build and run.

## Enabling AI Recommendations (optional)

The advisor works locally without any setup. For AI advice on Windows:

1. Create an API key at <https://platform.openai.com/api-keys> (make sure you have API credits).
2. Open **Edit environment variables for your account** from Windows Search.
3. Under *User variables*, add `OPENAI_API_KEY` with your key.
4. Fully close and reopen Qt Creator.
5. Run the app, open **AI Storage Advisor**, and tick the checkbox.

The default model is `gpt-6-luna`. To use another Chat Completions model, set `OPENAI_MODEL` to its API ID.

> Never paste your API key into source files or share it publicly.

## Quick Demo

Use a new test folder, not important files.

1. Create a folder `OS_Test` and a file `notes.txt` inside it.
2. Edit `notes.txt`, type `Hello OS`, and save.
3. Check **Properties**, then rename it to `lecture.txt`.
4. Create a `Backup` folder and copy `lecture.txt` into it.
5. Search for `lecture`.
6. Click **AI Storage Advisor** and compare the totals with your files.

## Limitations

- Deletion is **permanent** after confirmation
- Only regular files can be copied (not whole folders)
- Only empty folders can be deleted
- Existing files are never overwritten by create or copy
- Search is by name, in the current directory only
- Hidden items are not listed in the file view
- Sizes are logical file sizes (not physical disk usage), in decimal units (1 GB = 1,000,000,000 bytes)

## Operating Systems Concepts

| Topic | Connection |
|---|---|
| File-system management | Browsing, creating, renaming, copying, deleting |
| File management system calls | Implemented through Qt APIs for portability |
| Text editors and file modification | Built-in editor |
| I/O operations | Directory scanning and file reading/writing |

## Status

The source has been reviewed, but compilation and live API testing depend on having the Qt development libraries and a valid API key.

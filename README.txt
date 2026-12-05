FILE MANAGER - Operating Systems Project
C++ / Qt Widgets

Open in Qt Creator
1. Extract the ZIP file to a folder.
2. Open FileManager.pro using File > Open File or Project.
3. Select an installed Desktop Qt kit (Qt 5.15 or Qt 6).
4. Configure the project and press Ctrl+R to build and run.
Alternatively, open CMakeLists.txt in Qt Creator instead of FileManager.pro.

Source files
main.cpp          Starts QApplication and shows the window.
filemanager.h     Declares the FileManager class and its functions.
filemanager.cpp   Builds the GUI and implements the file operations.
resources.qrc     Embeds the ECU logo, header decoration, and icons.
assets/           PNG images included in both build configurations.

Appearance
Dark maroon action buttons, light gray sidebar and table, ECU logo,
and the File Manager title in title case. No external image paths.

Features
Browse directories, navigate up, refresh, search the current directory,
create files and folders, open files, rename items, copy regular files,
delete files and empty folders, edit UTF-8 text files, view file properties.

Course connection
Chapter 1, slide 39: File-System Management.
Chapter 2, slide 4: File-system manipulation and I/O operations.
Chapter 2, slides 13-14: APIs and the file copy system-call example.
Chapter 2, slide 21: File management system calls.
Chapter 2, slide 29: File management system programs.
Chapter 2, slide 31: File modification and text editors.
Qt APIs are used instead of direct operating-system calls for portability.

Suggested demonstration (use a new test folder, not important files)
1. Browse to Documents and create a folder named OS_Test.
2. Open OS_Test and create notes.txt.
3. Select notes.txt, click Edit text, type Hello OS, then save.
4. Select Properties and check the file size and modified date.
5. Rename notes.txt to lecture.txt.
6. Create a folder named Backup, then copy lecture.txt to Backup.
7. Search for lecture in the current directory.
8. Open Backup and check that the copied file exists.
9. Delete only test files, then delete the empty test folders.

Notes
File operations are real. Deletion is permanent after confirmation.
Copy supports regular files, not entire folders. Only empty folders can
be deleted. Existing files are not overwritten by create or copy.
The editor supports UTF-8 TXT, CPP, H, CSV, LOG and MD files up to 1 MB.
Search is by name in the current directory only. Hidden items are not listed.
The source was inspected, but the runtime environment did not include the
Qt development libraries, so compilation and GUI testing were not performed.

AI STORAGE ADVISOR
This version adds one button beside Delete. The existing File Manager
layout, colors, images, file operations and icons are unchanged.

1. Open a folder (for example Downloads) and click AI Storage Advisor.
2. The dialog scans the current folder and subfolders, including hidden
   regular files where accessible. It skips symbolic links and does not
   read file contents. Press Cancel to stop a long scan.
3. The total is the sum of logical file sizes, not physical disk space.
   The four categories use filename extensions. Sizes use decimal units
   (1 GB = 1,000,000,000 bytes). Largest Files displays up to three files.
4. Local recommendations appear first. Tick the checkbox to send only
   storage statistics to OpenAI and receive AI recommendations. No folder
   paths, file names or file contents are sent. Analyze Again refreshes
   the scan and sends new statistics only while the checkbox is checked.
   No files are changed or deleted by the advisor.

OpenAI setup (Windows)
- Create an API key at https://platform.openai.com/api-keys and enable
  API billing or ensure you have available API credits and model access.
- Open Edit environment variables for your account from Windows Search.
- Under User variables, add OPENAI_API_KEY and enter your own API key.
- Close and reopen Qt Creator completely so it inherits the variable.
- Run the project, open the advisor and tick the checkbox.
- Default model: gpt-6-luna. To use another compatible Chat Completions
  model, add OPENAI_MODEL as a user environment variable with its API ID.
- Do not paste the key into source files or share it with other people.
- Qt Network and SSL support plus an internet connection are required
  for online advice. The local analysis works without an API key.

New source files
storageadvisor.h / storageadvisor.cpp: scan, size calculations,
classification, chart, largest files, and the advisor window.
aiapiclient.h / aiapiclient.cpp: HTTPS request and JSON response handling.
The chart is drawn using QPainter; Qt Charts is not required.
Both qmake and CMake configurations include Qt Network.

Test with a new folder containing a few files of known sizes, including
one inside a subfolder. Compare the total and category sizes, then test
Analyze Again, Cancel, empty folders and the AI checkbox. If the API is
unavailable, the local recommendations are explicitly labeled as such.
The new version was statically reviewed; compiling and live API testing
require Qt development libraries and a valid API key, not available here.

# 🗂️ Mini Git — A Lightweight Version Control System in C++

\<p align="center">   \<img src="[https://img.shields.io/badge/Language-C%2B%2B-blue?logo=c%2B%2B](https://img.shields.io/badge/Language-C%2B%2B-blue?logo=c%2B%2B)" alt="C++">   \<img src="[https://img.shields.io/badge/Standard-C%2B%2B17-blue](https://img.shields.io/badge/Standard-C%2B%2B17-blue)" alt="C++17">   \<img src="[https://img.shields.io/badge/Platform-Windows-lightgrey?logo=windows](https://img.shields.io/badge/Platform-Windows-lightgrey?logo=windows)" alt="Windows">   \<img src="[https://img.shields.io/badge/Status-In%20Development-orange](https://img.shields.io/badge/Status-In%20Development-orange)" alt="In Development">   \<img src="[https://img.shields.io/badge/Project-Academic-purple](https://img.shields.io/badge/Project-Academic-purple)" alt="Academic Project"> \</p>

\<p align="center">   \<b>Understand Version Control. Build It From Scratch. 🚀\</b> \</p>

---

## 📌 About The Project

**Mini Git** is a simplified, Git-inspired version control system developed in **C++** as a first-semester Programming Fundamentals group project.

The project aims to recreate the fundamental concepts of Git by building a lightweight, command-line-based application that manages local project files, tracks changes, stores file snapshots, and maintains different versions of a project.

Instead of relying on existing version control libraries, Mini Git implements its core functionality from scratch using fundamental C++ programming concepts such as:

- 📂 File handling and file streams
- 🔤 Strings and string manipulation
- 🧩 Structures and user-defined functions
- 🔄 Dynamic memory allocation and pointers
- 📊 Arrays and structured programming
- ⚙️ Algorithms, conditions, and loops
- 🕒 File metadata and repository management

The ultimate goal is to understand how version control systems work internally while developing a functional educational alternative to basic Git operations.

## 🎯 Project Objectives

- Understand the core principles of version control systems.
- Track multiple files within a local project directory.
- Maintain different versions of project files through commits.
- Implement file staging and change detection.
- Explore branching and merging mechanisms.
- Apply fundamental C++ concepts to a practical software development project.
- Develop teamwork, problem-solving, testing, and debugging skills.

## ✨ Planned Features

Mini Git is being developed in three progressive levels.

### 🟢 Level 1 — Repository Management

The foundation of Mini Git focuses on creating repositories and managing file versions.

| Feature          | Description                                                         |
| ---------------- | ------------------------------------------------------------------- |
| `init`           | Initialize a Mini Git repository inside an existing project folder. |
| `add <file>`     | Track an individual project file.                                   |
| `add .`          | Track or stage all supported root-level project files.              |
| `status`         | Display tracked, staged, and modified files.                        |
| `unstage <file>` | Remove a file from the staging area.                                |
| `commit`         | Save a snapshot of the project state.                               |
| `history`        | Display previous commits.                                           |
| `restore <ID>`   | Restore a previous project version.                                 |

### 🟡 Level 2 — Branch Management

This level introduces independent development paths.

| Feature               | Description                 |
| --------------------- | --------------------------- |
| `branch`              | Display available branches. |
| `branch <name>`       | Create a new branch.        |
| `checkout <name>`     | Switch to another branch.   |
| `compare <ID1> <ID2>` | Compare two commits.        |

### 🔴 Level 3 — Advanced Version Control

The final development level introduces simplified merging and conflict management.

| Feature             | Description                                        |
| ------------------- | -------------------------------------------------- |
| `merge <branch>`    | Merge another branch into the current branch.      |
| Common Ancestor     | Identify the shared base commit between branches.  |
| Conflict Detection  | Detect files modified differently across branches. |
| Conflict Resolution | Allow users to resolve conflicting file changes.   |
| Merge Commit        | Record the result of a successful merge.           |

> **Note:** These are the planned system capabilities. Features will be marked as implemented as development progresses.

## 🏗️ System Architecture

Mini Git follows a modular, structured-programming architecture. Each component is responsible for a specific part of the version control process.

| Component             | Responsibility                                                  |
| --------------------- | --------------------------------------------------------------- |
| 🖥️ User Interface    | Handles user input, commands, and output.                       |
| ⚙️ Command Processor  | Interprets commands and dispatches operations.                  |
| 🧠 Core Logic         | Manages repository, staging, commits, branches, and merging.    |
| 📁 File Manager       | Validates, reads, copies, compares, and restores files.         |
| 💾 Repository Storage | Stores repository metadata, staged files, and commit snapshots. |

### 🔄 General Workflow

1. Initialize a project repository.
2. Track the files that should be managed.
3. Stage selected changes.
4. Create commits to preserve project snapshots.
5. View previous versions and restore them when necessary.
6. Create branches to maintain independent development paths.
7. Merge branches and handle conflicts.

## 📂 Project Structure

```text
Mini-Git/
│
├── include/                  # Header files
│   ├── repository.h
│   ├── file_manager.h
│   ├── staging_manager.h
│   ├── commit_manager.h
│   ├── branch_manager.h
│   ├── merge_manager.h
│   ├── history_manager.h
│   ├── command_processor.h
│   └── utilities.h
│
├── src/                      # Source implementations
│   ├── repository.cpp
│   ├── file_manager.cpp
│   ├── staging_manager.cpp
│   ├── commit_manager.cpp
│   ├── branch_manager.cpp
│   ├── merge_manager.cpp
│   ├── history_manager.cpp
│   └── utilities.cpp
│
├── tests/                    # Testing files
│
├── main.cpp                  # Application entry point
│
└── README.md                 # Project documentation
```

## 💾 Repository Storage Design

Each initialized project will contain a hidden `.minigit` directory that stores its version control information.

```text
MyProject/
│
├── index.html
├── style.css
├── script.js
│
└── .minigit/
    ├── HEAD.txt
    ├── branches.txt
    ├── commits.txt
    │
    ├── staging/
    │
    └── commits/
        ├── 1/
        │   ├── metadata.txt
        │   ├── index.html
        │   └── style.css
        │
        └── 2/
            ├── metadata.txt
            ├── index.html
            └── style.css
```

**Storage responsibilities:**

- `HEAD.txt` — identifies the currently selected branch.
- `branches.txt` — stores branch names and their latest commit IDs.
- `commits.txt` — maintains commit records.
- `staging/` — stores copies of files prepared for committing.
- `commits/` — stores individual commit snapshots and metadata.

Mini Git uses a simplified snapshot-based storage approach, where each commit preserves the complete state of the tracked project files.

## 🛠️ Technologies & Concepts

**Language:** C++

**Standard:** C++17

**Development Environment:** Visual Studio Code

**Compiler:** GCC (g++)

**Version Control:** Git & GitHub

**Core Programming Concepts:**

- Structures (`struct`)
- Pointers and dynamic memory allocation
- Dynamic arrays
- Functions and modular programming
- File input/output (`fstream`)
- String manipulation
- Conditional statements and loops
- Error handling and validation
- Algorithms and problem-solving

## 🚀 Getting Started

### Prerequisites

- Windows operating system
- Visual Studio Code (or another C++ editor)
- GCC C++ compiler (g++)

### 1. Clone the Repository

```bash
git clone <YOUR_GITHUB_REPOSITORY_URL>
```

### 2. Navigate to the Project Directory

```bash
cd Mini-Git
```

### 3. Compile the Project

The complete application will be compiled using:

```bash
g++ -std=c++17 -Iinclude main.cpp src/*.cpp -o MiniGit.exe
```

### 4. Run the Application

```powershell
.\MiniGit.exe
```

> **Development note:** Compilation and execution instructions may evolve as modules are integrated. The current implementation is under active development.

## 🧪 Testing

Testing is performed incrementally as individual modules are implemented.

Current File Manager tests include:

- Empty file path validation.
- Existing file validation.
- Missing file rejection.
- Directory rejection.
- Duplicate file detection.
- Dynamic array resizing.
- Tracking multiple project files.

Future testing will cover staging, commits, restoration, branches, and merge conflict handling.

## 👥 Team & Contributions

Mini Git is a collaborative academic group project developed as part of the Programming Fundamentals course.

Team members contribute to different modules, testing, documentation, and integration.

Contributions are coordinated through GitHub to maintain project history and collaboration.

## 📚 Learning Outcomes

Through Mini Git, we aim to gain practical experience in:

- Designing algorithms and structured solutions.
- Applying fundamental C++ programming concepts.
- Managing files and directories through C++.
- Understanding pointers and dynamic memory.
- Developing modular and reusable software.
- Testing, debugging, and validating program behaviour.
- Collaborating through Git and GitHub.

## 🔮 Future Improvements

Potential extensions beyond the initial academic scope include:

- Recursive directory tracking.
- Improved file comparison.
- More advanced merge strategies.
- Enhanced repository integrity checks.
- Cross-platform compatibility.
- More detailed command output.

## ⚠️ Disclaimer

Mini Git is an educational project inspired by Git. It is not intended to replace Git or provide production-level version control functionality.

It implements a simplified subset of version control concepts for learning and academic purposes.

---

\<p align="center">
&#x20; \<b>Built with 💻, ☕, and a lot of debugging.\</b>
&#x20; \<br>
&#x20; \<i>Mini Git — Small Project, Big Concepts. 🚀\</i>
\</p>

# Nexus

A Data Structures and Algorithms (DSA) Lab project built with C++, Qt Quick,
and QML.

Nexus combines a polished Qt interface with manually implemented data
structures. Users can create accounts, publish posts, connect with friends,
interact through likes and comments, search content, and undo recent actions.
Application state is persisted locally between sessions.

The application was designed to demonstrate how foundational DSA concepts can
support a complete desktop workflow. Instead of hiding the core behavior behind
framework collections, Nexus uses custom queue, linked-list, set, and stack
implementations throughout its business logic.

## Screenshots

| Sign In | Personalized Feed |
| --- | --- |
| ![Nexus sign-in screen](images/login-screen.png) | ![Nexus personalized feed](images/feed-screen.png) |

| Comments | People Directory |
| --- | --- |
| ![Nexus comments screen](images/comments-screen.png) | ![Nexus people directory](images/people-screen.png) |

| Profile Settings |
| --- |
| ![Nexus profile settings](images/profile-screen.png) |

## Highlights

- Responsive Qt Quick interface with a custom geometric visual identity
- Persistent accounts, posts, comments, friendships, likes, and viewed-post
  state
- Personalized feed ranking with newest-first ordering and a friend boost
- Live post search and searchable people directory
- Reciprocal friendship management
- Persistent comments with author-based deletion permissions
- Duplicate-safe likes with undo support
- Account deletion with related-data cleanup

## Feed Ranking

The default feed prioritizes relevant content while preserving predictable
ordering:

1. Unseen posts from friends
2. Other unseen posts
3. Previously opened posts from friends
4. Other previously opened posts

Posts are displayed newest-first within each group. Search results are also
shown newest-first and update as the user types.

## Data Structures

As a DSA Lab project, Nexus implements its primary data structures manually.
Each structure is connected to a visible application feature, making the
underlying behavior easier to inspect, test, and explain.

| Structure | Usage |
| --- | --- |
| Circular queue | Stores the master post feed |
| Doubly linked list | Stores friendships, comments, and post-like records |
| Set-style linked list | Enforces unique likes and tracks viewed post IDs |
| Linked stack | Stores undo history using LIFO behavior |
| Insertion sort | Orders feed results by timestamp or like count |
| Linear search | Searches post content and usernames |

## Architecture

Nexus follows a layered structure:

```text
Lab_Mid_Project/
|-- BusinessLogic/
|   |-- DSA/                 # Custom queue, stack, list, and set structures
|   |-- Models/              # User, post, comment, and like models
|   |-- FeedManager.*        # Feed, comments, likes, and ranking
|   |-- UserManager.*        # Accounts, friendships, and viewed state
|   |-- LikeManager.*        # Unique like relationships
|   `-- HistoryManager.*     # Undo coordination
|-- DataAccess/
|   `-- datalinklayer.*      # Local serialization and persistence
|-- Database/                # Runtime data directory
|-- QML/                     # Screens and reusable UI components
|-- QmlBridge.*              # Presentation-to-C++ bridge
|-- main.cpp
`-- CMakeLists.txt
```

The QML presentation layer communicates with C++ through `QmlBridge`.
Business-logic managers coordinate domain behavior, while `DataLinkLayer`
serializes records to local text files.

## Persistence

Runtime data is stored under `Lab_Mid_Project/Database/`:

```text
users.txt
posts.txt
likes.txt
```

The application creates these files automatically on launch. They are excluded
from version control so each clone starts with a clean local dataset.

## Tech Stack

- C++17
- Qt 6
- Qt Quick / QML
- CMake
- Qt Creator

## Getting Started

### Prerequisites

- Qt 6 with Qt Quick
- CMake 3.16 or newer
- A C++17-compatible compiler

### Qt Creator

1. Open `Lab_Mid_Project/CMakeLists.txt` in Qt Creator.
2. Select a Desktop kit.
3. Configure the project.
4. Build and run `appLab_Mid_Project`.

### Command Line

```bash
cmake -S Lab_Mid_Project -B Lab_Mid_Project/build
cmake --build Lab_Mid_Project/build
./Lab_Mid_Project/build/appLab_Mid_Project
```

The executable location may vary depending on the generator and build
configuration.

## Project Scope

Nexus is an educational desktop project designed to demonstrate core data
structures inside a complete application workflow. Persistence is intentionally
local and lightweight. For a production deployment, passwords should be salted
and hashed, and text-file storage should be replaced with a secure database.

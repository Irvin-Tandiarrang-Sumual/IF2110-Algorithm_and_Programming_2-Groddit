# GRODDIT - Social Media Platform

A command-line based social media application built in C that mimics the functionality of Reddit. This is the final project for Algorithm and Programming 2 (IF2110) course at ITB, Group B-1.

## Overview

**GRODDIT** is a terminal-based social media platform where users can:
- Register and login to their accounts
- Create and manage posts in different communities (subgreddits)
- Comment on posts and comment threads
- Vote on posts and comments (upvote, downvote, undo)
- Follow/unfollow other users
- Search for users, posts, and communities
- View personalized feed and trending posts
- Receive friend recommendations based on graph analysis

## Features

### Core Features
- **Authentication**: User registration and login system with password hashing and encryption options
- **Posts**: Create, view, and delete posts in specific subgreddits
- **Comments**: Add and delete comments on posts
- **Voting System**: Upvote, downvote, and undo votes on posts and comments
- **Communities**: Create and manage subgreddits (sub-communities)
- **Social Features**: 
  - Follow/unfollow users
  - View followers and following lists
  - Get personalized friend recommendations
- **Search**: Search for users, posts, and subgreddits
- **Feed**: View feed of posts from followed communities and users
- **Trending**: See trending posts based on voting activity

### Security Features
- **Password Hashing**: Optional password hashing for enhanced security
- **Content Encryption**: Optional encryption for sensitive content
- **Content Moderation**: Automatic content filtering based on configuration

## Project Structure

```
GRODDIT/
├── README.md                     # Project documentation
├── Makefile                      # Build configuration
├── bin/                          # Compiled executables
│   └── main                      # Main application binary
├── build/                        # Object files (.o)
│   ├── core/
│   └── utils/
├── src/                          # Source files
│   ├── main.c                    # Main entry point
│   ├── main.h                    # Main header
│   ├── adt/                      # Abstract Data Types headers
│   │   ├── adt-sederhana.h       # Simple data structures
│   │   ├── adt-string.h          # String operations
│   │   ├── boolean.h             # Boolean type definitions
│   │   ├── commands.h            # Command handlers
│   │   ├── content-moderation.h  # Content filtering
│   │   ├── graph.h               # Graph data structure (for recommendations)
│   │   ├── linked-list.h         # Linked list implementation
│   │   ├── load.h                # Data loading
│   │   ├── mesinkarakter.h       # Character machine for parsing
│   │   ├── mesinkata.h           # Word machine for parsing
│   │   ├── parser-karakter.h     # Character parser
│   │   ├── parser-kata.h         # Word parser
│   │   ├── save.h                # Data persistence
│   │   ├── security.h            # Security utilities
│   │   └── include-all.h         # Include all ADT headers
│   ├── core/                     # Core implementation
│   │   ├── adt-sederhana.c
│   │   ├── adt-string.c
│   │   ├── commands.c            # Command handlers implementation
│   │   ├── content-moderation.c
│   │   ├── graph.c               # Graph implementation
│   │   ├── linked-list.c
│   │   ├── load.c
│   │   ├── mesinkarakter.c
│   │   ├── mesinkata.c
│   │   ├── parser-karakter.c
│   │   ├── parser-kata.c
│   │   ├── save.c
│   │   └── security.c
│   └── utils/                    # Utility functions
│       ├── algorithms.c
│       ├── algorithms.h
│       ├── interface.c           # User interface
│       └── interface.h
├── config/                       # Configuration files
│   ├── default/                  # Default data
│   │   ├── comment.csv
│   │   ├── post.csv
│   │   ├── social.csv
│   │   ├── subgroddit.csv
│   │   ├── user.csv
│   │   └── voting.csv
│   ├── saved-file/               # User saved data
│   │   ├── comment.csv
│   │   ├── post.csv
│   │   ├── social.csv
│   │   ├── subgroddit.csv
│   │   ├── user.csv
│   │   └── voting.csv
│   ├── auto-generated-test/      # Auto-generated test data
│   │   ├── comment.csv
│   │   ├── post.csv
│   │   ├── social.csv
│   │   ├── subgroddit.csv
│   │   ├── user.csv
│   │   ├── voting.csv
│   │   └── summary_test_generator.py
│   ├── testasisten/              # Test assistant data
│   │   ├── comment.csv
│   │   ├── post.csv
│   │   ├── social.csv
│   │   ├── subgroddit.csv
│   │   ├── user.csv
│   │   └── voting.csv
│   └── contentModerationConfig.csv  # Content moderation rules
└── doc/                          # Documentation
```

## Available Commands

### Authentication Commands
- `REGISTER` - Create a new user account
- `LOGIN` - Log into an existing account
- `LOGOUT` - Log out from current account
- `QUIT` - Exit the application

### User Commands
- `PROFILE` - View your profile information
- `SEARCH_USER` - Search for other users
- `FOLLOW <username>` - Follow a user
- `UNFOLLOW <username>` - Unfollow a user
- `FOLLOWERS` - View your followers list
- `FOLLOWING` - View your following list
- `FRIEND_RECOMMENDATION` - Get friend recommendations based on graph analysis

### Post Commands
- `POST` - Create a new post in a subgroddit
- `VIEW_POST` - View posts from a specific subgroddit
- `DELETE_POST` - Delete one of your posts
- `SEARCH_POST` - Search for posts by content
- `SHOW_FEED` - Display your personalized feed
- `TRENDING` - View trending posts

### Comment Commands
- `COMMENT` - Add a comment to a post
- `DELETE_COMMENT` - Delete one of your comments

### Voting Commands
- `UPVOTE_POST` - Upvote a post
- `DOWNVOTE_POST` - Downvote a post
- `UNDO_VOTE_POST` - Undo your vote on a post
- `UPVOTE_COMMENT` - Upvote a comment
- `DOWNVOTE_COMMENT` - Downvote a comment
- `UNDO_VOTE_COMMENT` - Undo your vote on a comment

### Community Commands
- `CREATE_SUBGRODDIT` - Create a new community/subgroddit
- `VIEW_SUBGRODDIT` - View posts in a specific subgroddit
- `SEARCH_SUBGRODDIT` - Search for communities

### Data Persistence Commands
- `SAVE` - Save all data to CSV files
- `LOAD` - Load data from CSV files

### Security Commands
- `ENABLE_HASHING` - Enable password hashing
- `ENABLE_ENCRYPTION` - Enable content encryption
- `DISABLE_ENCRYPTION` - Disable content encryption

### System Commands
- `HELP` - Display help information

## Getting Started

### Prerequisites
- GCC compiler (or compatible C compiler)
- Make build system
- Windows Command Prompt, Linux/Unix terminal, or Windows Subsystem for Linux (WSL)

### Building the Project

```bash
# Build the project
make

# Build with debug flags
make debug

# Run the application
make run

# Clean build artifacts
make clean

# Clean everything including executables
make clean-all
```

### Running the Application

After building, you can run the application using:

```bash
./bin/main
```

Or use the makefile:

```bash
make run
```

## Usage Example

```
SELAMAT DATANG DI GRODDIT
TEKAN HELP JIKA BUTUH BANTUAN

>>> REGISTER
[Follow registration prompts]

>>> LOGIN
[Enter credentials]

>>> CREATE_SUBGRODDIT
[Create a new community]

>>> POST
[Create a post in a subgroddit]

>>> COMMENT
[Add a comment to a post]

>>> UPVOTE_POST
[Vote on a post]

>>> SAVE
[Save all data]

>>> QUIT
[Exit application]
```

## Data Structures

The project uses several important data structures:

- **Linked List**: For storing collections of users, posts, comments, etc.
- **Trie**: For efficient text search functionality
- **Graph**: For friend recommendation algorithm
- **Heap**: For managing trending posts (sorted by votes)
- **String ADT**: Custom string handling
- **Boolean Type**: Custom boolean implementation

## Security Features

- **Password Security**: Optional hashing using security module
- **Data Encryption**: Optional content encryption for sensitive data
- **Content Moderation**: Automatic filtering based on configured rules in `contentModerationConfig.csv`

## Data Persistence

All data is stored in CSV format in the `config/` directory:
- `user.csv` - User accounts and profile information
- `post.csv` - Posts created by users
- `comment.csv` - Comments on posts
- `subgroddit.csv` - Communities/subgreddits
- `social.csv` - Follow relationships
- `voting.csv` - User votes on posts and comments

## Project Information

- **Course**: IF2110 - Algorithm and Programming 2
- **Institution**: Bandung Institute of Technology (ITB)
- **Group**: K01 - B (K01-B-1)
- **Year**: 2025

## Key Features Implementation

### Advanced Algorithms
- **Trie Data Structure**: For efficient searching of users, posts, and subgreddits
- **Graph Traversal**: For friend recommendation based on follow relationships
- **Heap Sort**: For trending posts calculation
- **Hash Functions**: For password security

### Parser Implementation
- Custom character and word parsing machines for command processing
- Robust input validation and error handling

## Notes

- The application uses Indonesian language for user interface
- All data is automatically loaded on startup if available
- Data can be saved to persist changes across sessions
- The application supports multiple test datasets in the `config/` directory

## License

This project is part of the ITB Algorithm and Programming 2 course.

---

**For more information about specific features or implementation details, please refer to the source code in the `src/` directory.**

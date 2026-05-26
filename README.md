# 📚 Campus Library Management System (C++ OOP)

A data-relational backend architecture built in C++ that tracks literary asset inventories, status states, and search queries using Object-Oriented Principles and structural file streams.

## 🚀 Architectural Capabilities
- **Status State Machine:** Encapsulates book records inside an autonomous state structure to toggle availability states programmatically.
- **Sub-string Search Engine:** Implements algorithmic string parsing (`strstr`) enabling users to query data dynamically using partial titles or authors.
- **In-Place File Mutations:** Employs precise binary offset manipulation to stream state flags directly back to physical storage instantly.

## 🛠️ Execution Instuctions

Run these commands inside your local environment terminal:

```powershell
# Compile the library tracking binary
g++ library.cpp -o LibrarySystem.exe

# Execute the application layer
.\LibrarySystem.exe
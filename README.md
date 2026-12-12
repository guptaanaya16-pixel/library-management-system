# Library Management System (C++)

A console-based C++ mini project to manage basic library book records.

## Features
- Add a book
- List all books
- Search by book ID
- Issue a book
- Return a book
- Save and load records using `library.txt`

## Concepts used
- Classes and objects (`Book`, `Library`)
- STL `map` container
- File handling (`ifstream`, `ofstream`)
- Exception handling

## Compile and run

Using g++:

```bash
g++ -std=c++11 library.cpp -o library
./library
```

On Windows, run `library.exe` after compiling:

```bash
g++ -std=c++11 library.cpp -o library.exe
.\library.exe
```

The program creates/updates `library.txt` in the working directory when book records are saved.

**Author:** Naina Gupta  
**Course:** B.Tech CSE (AI)

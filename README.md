# Inverted Search in C

## 📌 Project Overview

Inverted Search is a technique used to efficiently search for words across multiple text files. Instead of searching each file individually, the program creates an index that maps each word to the files in which it occurs.

This project implements an **Inverted Search system using C and Data Structures** to index words from multiple files and retrieve the files containing a given word.

## 🚀 Features

* Creates an index of words from multiple text files.
* Searches for a specific word efficiently.
* Displays the files containing the searched word.
* Supports updating and displaying the search index.
* Handles duplicate words and file entries.
* Uses data structures for efficient searching and indexing.
* Includes input validation and error handling.

## 🔹 Operations

* Create Database
* Display Database
* Search
* Update Database
* Save Database

## 🗂️ Data Structures Used

* Linked Lists
* Hash Table
* Dynamic Memory Allocation
* Pointers

## ⚠️ Error Handling

The program handles common errors such as:

* Invalid file names
* Missing files
* Duplicate file entries
* Invalid search words
* Empty input

## 🛠️ Technologies Used

* **Language:** C
* **Concepts:** Data Structures, Hashing, Linked Lists, File Handling, Pointers
* **Compiler:** GCC
* **Platform:** Linux

## ▶️ How to Run

### 1. Clone the Repository

```bash
git clone <your-repository-url>
```

### 2. Navigate to the Project Directory

```bash
cd Inverted-Search
```

### 3. Compile the Program

```bash
gcc *.c -o inverted_search
```

### 4. Run the Program

```bash
./inverted_search
```

## 📂 Project Structure

```text
Inverted-Search/
│
├── main.c
├── create_database.c
├── search.c
├── update_database.c
├── display_database.c
├── save_database.c
├── inverted_search.h
└── README.md
```

## 📌 Sample Input

```text
Enter the word to search: embedded
```

## 📌 Sample Output

```text
Word: embedded
File: file1.txt
Count: 3

File: file2.txt
Count: 1
```

## 🎯 Learning Outcomes

* Understood the concept of inverted indexing.
* Strengthened knowledge of linked lists and hashing.
* Gained practical experience with file handling in C.
* Improved understanding of dynamic memory allocation and pointers.
* Developed efficient searching and indexing logic.

## 👨‍💻 Author

**Akash Vasu**

ECE | Embedded Systems Engineer


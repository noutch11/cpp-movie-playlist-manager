# C++ Movie Playlist Manager

A high-performance media management system demonstrating **Generic Programming**, **Custom Linked Data Structures**, and **Unit Testing** in C++.

## Key Engineering Features
* **Generic Queue Engine:** Designed and implemented a fully templated `Queue<T>` class, providing a reusable data structure for managed collections.
* **In-Place Node Sorting:** Developed a custom sorting algorithm within the Linked List architecture using node-swapping logic.
* **Dynamic Media Catalog:** Engineered a file-parsing system capable of managing a database of over 5,000 unique movies.
* **Integrated Unit Testing:** Features a dedicated test suite (`queue_test.cpp`) used to validate core logic and boundary conditions.

## Technical Engineering Highlights
* **Template Metaprogramming:** Utilized C++ templates to ensure the `Queue` class remains decoupled from specific entity logic.
* **Operator Overloading:** Overloaded relational operators to enable automated chronological sorting.
* **Complex Pointer Manipulation:** Managed a dynamic linked-list system with `m_head` and `m_tail` tracking for efficient insertions.
* **Memory Management & Safety:** Implemented deep-copy constructors and comprehensive destructors for dynamically allocated nodes.

## Project Structure
* **`Queue.cpp`**: The core templated Linked List engine.
* **`Movie.h / .cpp`**: The primary entity class with overloaded operators for sorting.
* **`MoviePlayer.h / .cpp`**: Application controller managing the catalog and playlist.

***

**Note:** This project was developed as part of the **CMSC 202: Computer Science II** curriculum at **UMBC**. While the core engine and data structures were independently developed, the initial project architecture and data files were provided as part of the coursework.

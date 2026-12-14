# Object-Oriented Library Management System

## Project Overview
This is a C++ Library Management System developed using Object-Oriented Programming concepts.

## Features
- Add books
- Register library members
- View books and members
- Search books by ID
- Issue books to members
- Return books
- Check book availability
- Save records to local files
- Load saved records when restarting

## OOP Concepts
- Encapsulation
- Classes and Objects
- Constructors
- Data Abstraction
- Composition

## Project Structure

LibraryManager/
|
|-- main.cpp
|-- README.md
|-- src/
|   |-- Book.h
|   |-- Book.cpp
|   |-- Member.h
|   |-- Member.cpp
|   |-- Loan.h
|   |-- Loan.cpp
|   |-- Library.h
|   |-- Library.cpp
|
|-- data/
|   |-- books.txt
|   |-- members.txt
|   |-- loans.txt
|
|-- docs/
|   |-- class-diagram.txt

## Requirements
- C++ compiler
- Windows Command Prompt

## Compile

g++ main.cpp src/Book.cpp src/Member.cpp src/Loan.cpp src/Library.cpp -o LibraryManager

## Run

LibraryManager.exe

## Developer
Manoj
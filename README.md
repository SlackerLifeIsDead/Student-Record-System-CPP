# 🎓 Student Records Project for Data Structures

This is my project for my Data Structures & Algorithms course at the University of Tehran. It's a C++ program to manage student records, built using a Red-Black Tree. It was a challenge, but it turned out pretty cool! 🤓

## ✨ So, why a Red-Black Tree?

For this project, we needed a data structure that was fast for adding, finding, and deleting students. A normal binary search tree can get really slow if the data is added in a certain order (it becomes like a linked list!).

A **Red-Black Tree** solves this problem because it's **self-balancing**. 🌳 It uses a clever system of node colors (red or black) and rotations to make sure the tree's height is always kept in check. This guarantees that all the main operations are always logarithmic, or **O(log n)**, which is super fast and efficient, no matter what.

Basically, it's a bit more complex to code, but it's worth it for the performance boost!

## 📂 How I Broke Down the Code

I split the project into three files to keep things organized:

### 1. `RedBlackTree.h` (The Header File) 📜
This is basically the "table of contents" for my Red-Black Tree. It defines the `Student` and `Node` structs, and lists all the functions that the tree class can do. It's like the plan for the main code.

### 2. `RedBlackTree.cpp` (The Logic) ⚙️
This is where all the magic happens! It has the actual code for all the functions from the header file. This part was the trickiest, especially implementing the `fixupInsert()` and `fixupDelete()` methods to handle all the rotations and re-coloring needed to keep the tree balanced.

### 3. `main.cpp` (The User Menu) 🖥️
This file is what the user actually sees and interacts with. It has the main menu, a bunch of functions to make sure the user doesn't enter invalid input (like a GPA of 50 or a non-numeric ID), and the main loop that runs the program. It takes the user's choice and calls the right function from my `RedBlackTree` class. It also handles saving and loading the student list to a `.csv` file so the data isn't lost.

## 🚀 How to Compile and Run It

I developed this on my laptop running Windows 10. You just need a C++ compiler like g++.

1.  Open up a terminal (Command Prompt or PowerShell).
2.  Navigate to the directory where you saved the `.cpp` and `.h` files.
3.  Compile everything together with this command:

```bash
g++ main.cpp RedBlackTree.cpp -o student_system.exe
```

4.  Once it's done, just run the program by typing:

```bash
./student_system.exe
```

And that's it! The menu should pop up. Hope you like it! 😊

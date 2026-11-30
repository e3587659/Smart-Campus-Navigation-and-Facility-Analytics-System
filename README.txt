Smart Campus Navigation and Facility Analytics System
CSCE 2110 - Project 2 (Final)
 
PURPOSE
A C++ program that loads campus data from four text files and lets the
user view and search facilities (custom hash table), explore building
connections (undirected graph with BFS), and manage the academic
department hierarchy (general tree).
 
BUILD (from the project's top folder)
    g++ -std=c++17 -Wall -Iinclude src/*.cpp -o campus
 
RUN
    ./campus                         uses the default data/ folder
    ./campus testdata/collision      uses another data folder (optional argument)
 
Files are loaded in this order: buildings.txt, connections.txt,
facilities.txt, departments.txt. Paths are relative to the folder the
program is run from.
 
DIRECTORY LAYOUT
    include/            header files (.h)
    src/                source files (.cpp)
        main.cpp              loads files and runs the menu (shared)
        FileHelp.cpp          trim, case, and split helpers (shared)
        FacilityHashTable.cpp custom ID hash table (Member A)
        FacilityManager.cpp   facility loading, searches, category report (Member A)
        CampusGraph.cpp       campus graph, BFS, shortest path (Member B)
        DepartmentTree.cpp    department tree and traversals (Member C)
    data/               instructor-provided data files (unchanged)
    testdata/           our own test data folders
        collision/      IDs that collide in the hash table
        invalid/        bad records, duplicates, Windows line endings
        missing/        missing data files and an empty department tree
        empty/          empty data files
        categories/     categories with different capital letters
        ties/           tied shortest paths and tied highest degree
    README.txt, design_document.txt, test_results.txt, CONTRIBUTIONS.txt,
    CODE_REVIEW.txt
 
HASH FUNCTION
    djb2: start at 5381, then hash = hash * 33 + character.
    Bucket = hash % 101.
 
COLLISION STRATEGY
    Separate chaining which is a list that is integrated in each bucket.
 
GRAPH
    Adjacency list which helps for each separate building neighbors tracked in a list.

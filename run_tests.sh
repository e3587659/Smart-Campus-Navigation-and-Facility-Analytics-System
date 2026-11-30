#!/bin/bash
# Runs all the tests and shows PASS or FAIL
# To run this on cell use "bash run_tests.sh"

# Builds the program first
g++ -std=c++17 -Wall -Iinclude src/*.cpp -o campus || { echo "BUILD FAILED"; exit 1; }
echo "Build: PASS"
echo

# sees if it is a pass or fail
pass=0; fail=0

# Runs one test and checks if the expected text shows up
check() {
    out=$(printf "$3" | ./campus $5 2>&1)
    if echo "$out" | grep -qF -- "$4"; then
        echo "PASS  $1  $2"; pass=$((pass+1))
    else
        echo "FAIL  $1  $2   (expected: $4)"; fail=$((fail+1))
    fi
}

# Facility tests (Mias part)
echo "--- Facilities (Member A) ---"
check 1  "View all facilities"            '1\n0\n'                 "Total facilities: 10"
check 2  "ID search F004"                 '2\nF004\n0\n'           "Computer Lab A"
check 3  "ID search lowercase f004"       '2\nf004\n0\n'           "Computer Lab A"
check 4  "ID search invalid 004"          '2\n004\n0\n'            "Invalid"
check 5  "ID search not found F999"       '2\nF999\n0\n'           "F999"
check 6  "Name search Room 101"           '3\nRoom 101\n0\n'       "Matches: 2"
check 7  "Name search any case"           '3\nroom 205\n0\n'       "Matches: 1"
check 8  "Name search no match"           '3\nNothing\n0\n'        "Matches: 0"
check 9  "Category search any case"       '4\nCOMPUTER LAB\n0\n'   "Matches: 2"
check 10 "Category search outer spaces"   '4\n  classroom  \n0\n'  "Matches: 3"
check 11 "Category search no match"       '4\nfood\n0\n'           "Matches: 0"
check 12 "Category report (sample)"       '16\n0\n'                "30.0%"
check 13 "Category report mixed case"     '16\n0\n'                "75.0%"  testdata/categories
check 14 "Category report no facilities"  '16\n0\n'                "Total: 0"  testdata/empty
check 15 "Hash collisions"                '0\n'                    "collisions: 2"  testdata/collision

echo
# Graph tests (Mike's part)
echo "--- Graph (Member B) ---"
check 16 "Graph counts"                   '6\n0\n'                 "Total buildings: 7"
check 17 "BFS from Library"               '7\nLibrary\n0\n'        "6 of 7"
check 18 "BFS from Observatory"           '7\nObservatory\n0\n'    "1 of 7"
check 19 "BFS unknown start"              '7\nMars\n0\n'           "Mars"
check 20 "Shortest path 3 connections"    '8\nLibrary\nEngineering Building\n0\n'  "Number of connections: 3"
check 21 "Path tie via Student Union"     '8\nLibrary\nGym\n0\n'   "Student Union"
check 22 "Path same building"             '8\nLibrary\nLibrary\n0\n'  "Number of connections: 0"
check 23 "Path no route"                  '8\nLibrary\nObservatory\n0\n'  "No path"
check 24 "Path tie own file"              '8\nHall A\nHall D\n0\n' "Hall B"  testdata/ties
check 25 "Connectivity report"            '17\n0\n'                "Connected Components: 2"

echo
# Tree tests (Marvelous's part)
echo "--- Tree (Member C) ---"
check 26 "Search root"                    '10\nuniversity\n0\n'    "Parent: None"
check 27 "Search missing"                 '10\nNope\n0\n'          "not found"
check 28 "Hierarchy 4-space indent"       '11\n0\n'                "        Physics"
check 29 "Postorder ends with root"       '13\n0\n'                "College of Science -> University"
check 30 "Level-order"                    '14\n0\n'                "University -> College of Engineering -> College of Science"
check 31 "Statistics (sample)"            '15\n0\n'                "Tree height: 2"
check 32 "Statistics empty tree"          '15\n0\n'                "N/A"  testdata/empty
check 33 "Add root to empty tree"         '9\nRoot\n15\n0\n'       "Leaf departments: 1"  testdata/empty
check 34 "Add with unknown parent"        '9\nNew\nNowhere\n0\n'   "unknown parent"
check 35 "Add duplicate"                  '9\nphysics\nUniversity\n0\n'  "duplicate"

echo
# Menu and file loading tests
echo "--- Menu and loading ---"
check 36 "Letters at menu"                '\x61bc\n0\n'            "not a number"
check 37 "Out of range menu"              '99\n0\n'                "out of range"
check 38 "Blank name"                     '3\n\n0\n'               "rror"
check 39 "Missing files"                  '0\n'                    "cannot open"  testdata/missing
check 40 "Bad records warned"             '0\n'                    "Warning"  testdata/invalid

echo
# Shows the totals
echo "Passed: $pass   Failed: $fail"

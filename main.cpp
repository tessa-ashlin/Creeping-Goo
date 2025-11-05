// Tessa Ashlin (tea230000)

// Creeping Goo program that simulates blobs moving across a grid-- dying and being created based
// on how many neighbors they have in different cells. If a cell has three neighbors, it can populate
// with a blob. If it has more than three neighbors, or less than three neighbors, the blob inside
// the cell dies.

#include <iostream>
#include <memory>
#include <fstream>
#include <string>
using namespace std;

// Function prototypes

void displayWorld (const unique_ptr<char []> &blobWorld, int colCount, int cellCount, int turn);
bool checkNeighbors (const unique_ptr<char []> &blobWorld, int colCount, int cell, int rowCount);
void updateWorld (const unique_ptr<char []> &blobWorld, int colCount, int rowCount);

int main()
{
    // Prompt the user for a file name, then initialize a variable to store that name

    cout << "Enter the name of the file: ";
    string filename;
    cin >> filename;

    // Prompt the user to enter their desired turn count, and ask again if
    // they enter an incorrect one

    int turnCount = 0;

    do {
        cout << "Enter the desired number of turns (1-10): ";
        cin >> turnCount;
    } while (turnCount > 10 || turnCount < 1);
    
    cout << endl;

    // Create variables to store information about the grid world to be created-- the number of
    // cells, columns, and rows

    int cell = 0, cellCount = 0, rowCount = 0, colCount = 0;
    string rowStr;

    // Open the file specified by the user
    ifstream inputFile;
    inputFile.open(filename);

    // Check if file opens correctly-- if not, send an error message

    if (inputFile)
    {
        // Read the first line to get the number of columns, then
        // increment the row count

        while (getline(inputFile, rowStr, '\n'))
        {
            colCount = static_cast<int>(rowStr.length());
            rowCount++;
        }
    }
    else
    {
        cout << filename << " could not be opened.";
    }

    // Close the file

    inputFile.close();

    // Create the blob world array with the size information just found from the file
    cellCount = rowCount * colCount;
    unique_ptr<char []> blobWorld(new char[cellCount]);

    // Open the file again and reset cellCount to 0

    inputFile.open(filename);
    cellCount = 0;

    // Make sure the file opens correctly before doing anything else

    if (inputFile)
    {

        // While the file is read by rowStr, put everything in rowStr into the blob world array

        while (getline(inputFile, rowStr, '\n'))
        {
            for(cell = 0; cell < colCount; cell++)
            {
                *(blobWorld.get() + cellCount) = rowStr.at(cell);
                cellCount++;
            }
        }

        // Update the world based on how many neighbors the cells have, then display the new world.
        // Do this for as many turns as the user specified
        
        for (int turn = 1; turn <= turnCount; turn++)
        {
            // Debug statement
            //displayWorld (blobWorld.get(), colCount, cellCount, turn);

            updateWorld(blobWorld, colCount, rowCount);
            displayWorld (blobWorld, colCount, cellCount, turn);
        }
    }

    inputFile.close();
}

// A functuon that creates an array of booleans which determines if new blobs should be created
// Receives: Blob world array, the column sizes, and the row count (for sizing)
// Returns: N/A, just updates the array

void updateWorld (const unique_ptr<char []> &blobWorld, int colCount, int rowCount)
{
    // Create a dynamic array of booleans to determine if a blob should or should not exist

    unique_ptr<bool []> worldChanges(new bool[rowCount * colCount]);
    int cell = 0;

    // Assign each cell in the worldChanges array a 0 or a 1 depending on how many neighbors it has.
    // Empty cells with 3 neighbors will become populated (1), full cells with 2-3 will stay full
    // (also 1), and everything else will get a 6 and stay/become an empty cell (0)

    for (; cell < rowCount * colCount; cell++)
    {
        *(worldChanges.get() + cell) = checkNeighbors(blobWorld, colCount, cell, rowCount);
    }

    // Create or destroy blobs based on the worldChanges array (0s become ' ' characters, 1s become
    // '*' characters)

    for (cell = 0; cell < rowCount * colCount; cell++)
    {
        // Create blobs

        if (*(worldChanges.get() + cell))
        {
            *(blobWorld.get() + cell) = '*';
        }

        // Destroy blobs

        else
        {
            *(blobWorld.get() + cell) = ' ';
        }
 
    }

}

// A function that displays an array in a grid format
// Receives: The array to be displayed, its columns, and its total cell count, as well as the turn
// Returns: N/A, just displays a message

void displayWorld (const unique_ptr<char []> &blobWorld, int colCount, int cellCount, int turn)
{
    // Display the turn count

    cout << "TURN " << turn << endl << endl;

    // Create a variable to store the number of columns the loop is on so that when it reaches
    // the max number of columns on the grid, it will display information on a new line

    int cols = 0;

    //Debugging statements
    //cout<< "blobWorld: " << blobWorld;
    //cout << "\n worldStr: " << worldStr;

    // Display the blob world array

    for(int cell = 0; cell < cellCount; cell++)
    {
        cout << *(blobWorld.get() + cell);
        cols++;

        if (cols == colCount)
        {
            cout << endl;
            cols = 0;
        }
    }

    cout << endl;

}


// A function that checks how many neighbors a blob has
//Receives: The blobWorld character array, the column count of the array (an integer), and
//          the cell number to be tested
// Returns: A boolean to be put into an array of world changes

bool checkNeighbors (const unique_ptr<char []> &blobWorld,  int colCount,  int cell, int rowCount)
{
    int neighborCount = 0;
    int neighborCell = 0;
    
    // Decide if the cell is on a left border
    
    bool isLeftBorder = 0;

    for (int i = 0; i < rowCount; i++)
    {
            
        if (cell == (colCount * i))
            {
                // The cell is a left border

                isLeftBorder = 1;

                // Debugging statement
                //cout << " LEFT BORDER ";
            }
    }

        // Determine if the cell is on a right border

    bool isRightBorder = 0;

    for (int i = 0; i < rowCount; i++)
    {
        if (cell == (colCount * i) - 1)
        {
            // The cell is a right border

            isRightBorder = 1;

            // Debugging statement
            //cout << " RIGHT BORDER " ;
        }

        if (cell == (colCount * rowCount) - 1)
            {
                // The cell is the last right border

                isRightBorder = 1;

                //Debugging statement
                //cout << "right";
            }
    }

    // Check if the cell is at the bottom border

    bool isBottom = 0;

    if (cell >= ((rowCount * colCount) - (colCount))){
        isBottom = 1;

        // Debugging
        //cout << "bottom";
    }

    //  Determine if the cell is at the top border

    bool isTop = 0;

    if (cell < colCount){
        isTop = 1;

        // Debugging
        //cout << "top";
    }

    // Check to the right of the cell if it isn't on a border

    if (!isRightBorder)
    {
        neighborCell = cell + 1;
        if (*(blobWorld.get() + neighborCell) == '*')
        {
            neighborCount++;
        }
    }

    // Check to the left of the cell if it's not on a border

    if (!isLeftBorder)
    {
        neighborCell = cell - 1;
        if (*(blobWorld.get() + neighborCell) == '*')
        {
            neighborCount++;
        }
    }

    // Check below the cell and to the left of it isn't on a left border 
    // or at the bottom

    if (!isLeftBorder && !isBottom)
    {
        neighborCell = cell - 1 + colCount;
        if (*(blobWorld.get() + neighborCell) == '*')
        {
            neighborCount++;
        }
    }

    // Check directly below the cell if it isn't at the bottom border

    if(!isBottom)
    {
        neighborCell = cell + colCount;
        if (*(blobWorld.get() + neighborCell) == '*')
        {
            neighborCount++;
        }
    }

    // Check below the cell and to the right of it if it is not on a right border or
    // at the bottom border

    if (!isRightBorder && !isBottom)
    {
        neighborCell = cell + 1 + colCount;
        if (*(blobWorld.get() + neighborCell) == '*')
        {
            neighborCount++;
        }
    }

    // Check above the cell and to the right of it
    if (!isRightBorder && !isTop)
    {
        neighborCell = cell + 1 - colCount;
        if (*(blobWorld.get() + neighborCell) == '*')
        {
            neighborCount++;
        }
    }

    // Check directly above the cell

    if (!isTop)
    {
        neighborCell = cell - colCount;
        if (*(blobWorld.get() + neighborCell) == '*')
        {
            neighborCount++;
        }
    }

    // Check above the cell and to the left of it if it's not on a border

    if (!isLeftBorder && !isTop)
    {
        neighborCell = cell - 1 - colCount;
        if (*(blobWorld.get() + neighborCell) == '*')
        {
            neighborCount++;
        }
    }

    // If the cell is full and has 2 neighbors, it will stay full

    if (neighborCount == 2 && *(blobWorld.get() + cell) == '*')

    {
        //Debug statement
        cout << "\ncell: " << cell << " has: " << neighborCount << " so it stays.";

        return 1;
    }

    // If the cell has 3 neighbors, it will stay full or be populates

    if (neighborCount == 3)
    {
        //Debug statement
        cout << "\ncell: " << cell << " has: " << neighborCount << " so it stays/is populated.";

        return 1;
    }

    // Otherwise, it will not be populated or it will die

    // Debugging statement
    cout << "\ncell: " << cell << " has: " << neighborCount << " so it dies.";
     
    return 0;
}

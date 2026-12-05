#include <iostream>
#define _USE_MATH_DEFINES
#include <cmath>
#include <array>
#include <vector>
#include "../../../include/Algorithms/PathfindingAlghorithms/a_star.hpp"

using namespace std;

// A Utility Function to check whether given cell (row, column) is a valid cell or not.
// "I sure hope it is."
bool  a_star::isValid(int row, int col) {
    // Returns true if row number and column number is in range.
    return (row >= 0) && (row < ROW) && (col >= 0) && (col < COL);
}

// A Utility Function to check whether the path in the direction of the target cell is blocked or not.
bool  a_star::isUnBlocked(const array<array<Tile, ROW>, COL>& maze, int origin_row, int origin_column, int target_row, int target_column) {
    // Returns true if the cell is not blocked else false

    Direction target_direction;

    if (origin_row < target_row && origin_column == target_column) {
        target_direction = NORTH;
    }
    else if (origin_row > target_row && origin_column == target_column) {
        target_direction = SOUTH;
    }
    else if (origin_row == target_row && origin_column < target_column) {
        target_direction = EAST;
    }
    else if (origin_row == target_row && origin_column > target_column) {
        target_direction = WEST;
    }
    else {
        if (pathfindingCompleted) { //Debug
            std::cout << "[A*]: Invalid target direction." << std::endl;
        } //Debug
        return false;
    }

    switch (target_direction) {
    case NORTH:
        if (maze[origin_row][origin_column] & 0b01000000) {
            return true;
        }
        break;
    case EAST:
        if (maze[origin_row][origin_column] & 0b00010000) {
            return true;
        }
        break;
    case SOUTH:
        if (maze[origin_row][origin_column] & 0b00000100) {
            return true;
        }
        break;
    case WEST:
        if (maze[origin_row][origin_column] & 0b00000001) {
            return true;
        }
        break;
    default:
        break;
    }

    return false;
}

// A Utility Function to check whether destination cell has
// been reached or not
bool  a_star::isDestination(int row, int col, Pair dest)
{
    if (row == dest.first && col == dest.second)
        return (true);
    else
        return (false);
}

// A Utility Function to calculate the 'h' heuristics.
double  a_star::calculateHeuristicValue(int row, int col, Pair dest)
{
    // Return using the distance formula.
    return (
        (double)sqrt((row - dest.first) * (row - dest.first) + (col - dest.second) * (col - dest.second)));
}

// A Utility Function to trace the path from the origin point to destination.
void  a_star::tracePath(cell cellDetails[][COL], Pair dest) {
    printf("\nThe Path is ");
    int row = dest.first;
    int col = dest.second;

    stack<Pair> Path;
    stack<cell> cellPath;

    while (!(cellDetails[row][col].parent_i == row && cellDetails[row][col].parent_j == col))
    {
        Path.push(make_pair(row, col));
        int temp_row = cellDetails[row][col].parent_i;
        int temp_col = cellDetails[row][col].parent_j;
        row = temp_row;
        col = temp_col;
    }

    Path.push(make_pair(row, col));
    
    while (!Path.empty())
    {
        pair<int, int> p = Path.top();
        Path.pop();
        printf("-> (%d,%d) ", p.first, p.second);
    }

    return;
}

// A Function to find the shortest path between a given origin point cell to a destination cell according to A* Search Algorithm.
void  a_star::aStarSearch(const array<array<Tile, ROW>, COL>& maze, Pair src, Pair dest)
{
    // If the origin point is out of range.
    if (isValid(src.first, src.second) == false) {
        printf("[A* | ERROR]: Origin point is invalid.\n");
        return;
    }

    // If the destination is out of range
    if (isValid(dest.first, dest.second) == false) {
        printf("[A* | ERROR]: Destination (%d, %d) is invalid.\n", dest.first, dest.second);
        return;
    }

    // May not be needed since our cells don't act as walls, so they cannot be blocked this way.

    // // Either the source or the destination is blocked
    // if (isUnBlocked(maze, src.first, src.second) == false ||
    //     isUnBlocked(maze, dest.first, dest.second) == false)
    // {
    //     printf("[A* | ERROR]: Origin point or the destination is blocked.\n");
    //     return;
    // }

    // If the destination cell is the same as source cell
    if (isDestination(src.first, src.second, dest) == true)
    {
        printf("[A* | ERROR]: Origin point is the same as the destination.\n");
        return;
    }

    // Create a closed list and initialise it to false which means that no cell has been included yet.
    // This closed list is implemented as a boolean 2D array.
    bool closedList[ROW][COL];
    memset(closedList, false, sizeof(closedList));

    // Declare a 2D array of structure to hold the details of that cell.
    cell cellDetails[ROW][COL];

    int i, j;

    for (i = 0; i < ROW; i++)
    {
        for (j = 0; j < COL; j++)
        {
            cellDetails[i][j].f = FLT_MAX;
            cellDetails[i][j].g = FLT_MAX;
            cellDetails[i][j].h = FLT_MAX;
            cellDetails[i][j].parent_i = -1;
            cellDetails[i][j].parent_j = -1;
        }
    }

    // Initialising the parameters of the starting node
    i = src.first, j = src.second;
    cellDetails[i][j].f = 0.0;
    cellDetails[i][j].g = 0.0;
    cellDetails[i][j].h = 0.0;
    cellDetails[i][j].parent_i = i;
    cellDetails[i][j].parent_j = j;

    /*
     Create an open list having information as:
     <f, <i, j>>
     where f = g + h; and i, j are the row and column index of that cell.
     Note that 0 <= i <= ROW-1 & 0 <= j <= COL-1.
     This open list is implemented as a set of pair of pair.*/
    set<two_pair> openList;

    // Put the starting cell on the open list and set its 'f' as 0.
    openList.insert(make_pair(0.0, make_pair(i, j)));

    // This boolean value is set to false as initially the destination is not reached.
    bool foundDestination = false;

    while (!openList.empty() && !pathfindingCompleted) //Debug
    {
        two_pair p = *openList.begin();

        // Remove this vertex from the open list.
        openList.erase(openList.begin());

        // Add this vertex to the closed list.
        i = p.second.first;
        j = p.second.second;
        closedList[i][j] = true;

        /*
         Generating all the 8 successor of this cell:

              N.W   N   N.E
                \   |   /
                 \  |  /
             W----Cell----E
                  / | \
                 /  |  \
               S.W  S  S.E

         Cell-->Popped Cell (i, j)
         N -->  North       (i-1, j)
         S -->  South       (i+1, j)
         E -->  East        (i, j+1)
         W -->  West           (i, j-1)
         N.E--> North-East  (i-1, j+1)
         N.W--> North-West  (i-1, j-1)
         S.E--> South-East  (i+1, j+1)
         S.W--> South-West  (i+1, j-1)*/

        // To store the 'g', 'h' and 'f' of the 8 successors.
        double gNew, hNew, fNew;

        //----------- 1st Successor (North) ------------

        // Only process this cell if this is a valid one.
        if (isValid(i - 1, j) == true) {
            // If the destination cell is the same as the current successor.
            if (isDestination(i - 1, j, dest) == true) {
                // Set the Parent of the destination cell
                cellDetails[i - 1][j].parent_i = i;
                cellDetails[i - 1][j].parent_j = j;
                printf("The destination cell is found1\n");
                tracePath(cellDetails, dest);
                foundDestination = true;
                pathfindingCompleted = true; //Debug
                return;
            }
            // If the successor is already on the closed list or if it is blocked, then ignore it.
            // Else do the following:
            else if (closedList[i - 1][j] == false && isUnBlocked(maze, i, j, i - 1, j) == true) {
                gNew = cellDetails[i][j].g + 1.0;
                hNew = calculateHeuristicValue(i - 1, j, dest);
                fNew = gNew + hNew;

                // If it isn’t on the open list, add it to the open list, make the current square the parent of this square and 
                //record the f, g, and h costs of the square cell.
                //                OR
                // If it is on the open list already, check to see if this path to that square is better, using 'f' cost as the measure.
                if (cellDetails[i - 1][j].f == FLT_MAX || cellDetails[i - 1][j].f > fNew) {
                    openList.insert(make_pair(fNew, make_pair(i - 1, j)));

                    // Update the details of this cell.
                    cellDetails[i - 1][j].f = fNew;
                    cellDetails[i - 1][j].g = gNew;
                    cellDetails[i - 1][j].h = hNew;
                    cellDetails[i - 1][j].parent_i = i;
                    cellDetails[i - 1][j].parent_j = j;
                }
            }
        }

        //----------- 2nd Successor (South) ------------

        // Only process this cell if this is a valid one
        if (isValid(i + 1, j) == true)
        {
            // If the destination cell is the same as the current successor.
            if (isDestination(i + 1, j, dest) == true)
            {
                // Set the Parent of the destination cell
                cellDetails[i + 1][j].parent_i = i;
                cellDetails[i + 1][j].parent_j = j;
                printf("The destination cell is found2\n");
                tracePath(cellDetails, dest);
                printf(".\n"); //Debug
                foundDestination = true;
                pathfindingCompleted = true; //Debug
                return;
            }
            // If the successor is already on the closed list or if it is blocked, then ignore it.
            // Else do the following:
            else if (closedList[i + 1][j] == false && isUnBlocked(maze, i, j, i + 1, j) == true)
            {
                gNew = cellDetails[i][j].g + 1.0;
                hNew = calculateHeuristicValue(i + 1, j, dest);
                fNew = gNew + hNew;

                // If it isn’t on the open list, add it to the open list, make the current square the parent of this square and 
                //record the f, g, and h costs of the square cell.
                //                OR
                // If it is on the open list already, check to see if this path to that square is better, using 'f' cost as the measure.
                if (cellDetails[i + 1][j].f == FLT_MAX || cellDetails[i + 1][j].f > fNew)
                {
                    openList.insert(make_pair(fNew, make_pair(i + 1, j)));
                    // Update the details of this cell.
                    cellDetails[i + 1][j].f = fNew;
                    cellDetails[i + 1][j].g = gNew;
                    cellDetails[i + 1][j].h = hNew;
                    cellDetails[i + 1][j].parent_i = i;
                    cellDetails[i + 1][j].parent_j = j;
                }
            }
        }

        //----------- 3rd Successor (East) ------------

        // Only process this cell if this is a valid one.
        if (isValid(i, j + 1) == true)
        {
            // If the destination cell is the same as the current successor.
            if (isDestination(i, j + 1, dest) == true)
            {
                // Set the Parent of the destination cell
                cellDetails[i][j + 1].parent_i = i;
                cellDetails[i][j + 1].parent_j = j;
                printf("The destination cell is found3\n");
                tracePath(cellDetails, dest);
                foundDestination = true;
                pathfindingCompleted = true; //Debug
                return;
            }

            // If the successor is already on the closed list or if it is blocked, then ignore it.
            // Else do the following:
            else if (closedList[i][j + 1] == false && isUnBlocked(maze, i, j, i, j + 1) == true)
            {
                gNew = cellDetails[i][j].g + 1.0;
                hNew = calculateHeuristicValue(i, j + 1, dest);
                fNew = gNew + hNew;

                // If it isn’t on the open list, add it to the open list, make the current square the parent of this square and 
                //record the f, g, and h costs of the square cell.
                //                OR
                // If it is on the open list already, check to see if this path to that square is better, using 'f' cost as the measure.
                if (cellDetails[i][j + 1].f == FLT_MAX || cellDetails[i][j + 1].f > fNew)
                {
                    openList.insert(make_pair(fNew, make_pair(i, j + 1)));

                    // Update the details of this cell.
                    cellDetails[i][j + 1].f = fNew;
                    cellDetails[i][j + 1].g = gNew;
                    cellDetails[i][j + 1].h = hNew;
                    cellDetails[i][j + 1].parent_i = i;
                    cellDetails[i][j + 1].parent_j = j;
                }
            }
        }

        //----------- 4th Successor (West) ------------

        // Only process this cell if this is a valid one.
        if (isValid(i, j - 1) == true)
        {
            // If the destination cell is the same as the current successor.
            if (isDestination(i, j - 1, dest) == true)
            {
                // Set the Parent of the destination cell
                cellDetails[i][j - 1].parent_i = i;
                cellDetails[i][j - 1].parent_j = j;
                printf("The destination cell is found4\n");
                tracePath(cellDetails, dest);
                foundDestination = true;
                pathfindingCompleted = true; //Debug
                return;
            }

            // If the successor is already on the closed list or if it is blocked, then ignore it.
            // Else do the following:
            else if (closedList[i][j - 1] == false && isUnBlocked(maze, i, j, i, j - 1) == true)
            {
                gNew = cellDetails[i][j].g + 1.0;
                hNew = calculateHeuristicValue(i, j - 1, dest);
                fNew = gNew + hNew;

                // If it isn’t on the open list, add it to the open list, make the current square the parent of this square and 
                //record the f, g, and h costs of the square cell.
                //                OR
                // If it is on the open list already, check to see if this path to that square is better, using 'f' cost as the measure.
                if (cellDetails[i][j - 1].f == FLT_MAX || cellDetails[i][j - 1].f > fNew)
                {
                    openList.insert(make_pair(fNew, make_pair(i, j - 1)));

                    // Update the details of this cell.
                    cellDetails[i][j - 1].f = fNew;
                    cellDetails[i][j - 1].g = gNew;
                    cellDetails[i][j - 1].h = hNew;
                    cellDetails[i][j - 1].parent_i = i;
                    cellDetails[i][j - 1].parent_j = j;
                }
            }
        }

        //----------- 5th Successor (North-East) ------------

        // Only process this cell if this is a valid one.
        if (isValid(i - 1, j + 1) == true)
        {
            // If the destination cell is the same as the current successor.
            if (isDestination(i - 1, j + 1, dest) == true)
            {
                // Set the Parent of the destination cell.
                cellDetails[i - 1][j + 1].parent_i = i;
                cellDetails[i - 1][j + 1].parent_j = j;
                printf("The destination cell is found5\n");
                tracePath(cellDetails, dest);
                foundDestination = true;
                pathfindingCompleted = true; //Debug
                return;
            }

            // If the successor is already on the closed list or if it is blocked, then ignore it.
            // Else do the following:
            else if (closedList[i - 1][j + 1] == false && isUnBlocked(maze, i, j, i - 1, j + 1) == true)
            {
                gNew = cellDetails[i][j].g + 1.414;
                hNew = calculateHeuristicValue(i - 1, j + 1, dest);
                fNew = gNew + hNew;

                // If it isn’t on the open list, add it to the open list, make the current square the parent of this square and 
                //record the f, g, and h costs of the square cell.
                //                OR
                // If it is on the open list already, check to see if this path to that square is better, using 'f' cost as the measure.
                if (cellDetails[i - 1][j + 1].f == FLT_MAX || cellDetails[i - 1][j + 1].f > fNew)
                {
                    openList.insert(make_pair(fNew, make_pair(i - 1, j + 1)));

                    // Update the details of this cell.
                    cellDetails[i - 1][j + 1].f = fNew;
                    cellDetails[i - 1][j + 1].g = gNew;
                    cellDetails[i - 1][j + 1].h = hNew;
                    cellDetails[i - 1][j + 1].parent_i = i;
                    cellDetails[i - 1][j + 1].parent_j = j;
                }
            }
        }

        //----------- 6th Successor (North-West) ------------

        // Only process this cell if this is a valid one.
        if (isValid(i - 1, j - 1) == true)
        {
            // If the destination cell is the same as the current successor.
            if (isDestination(i - 1, j - 1, dest) == true)
            {
                // Set the Parent of the destination cell.
                cellDetails[i - 1][j - 1].parent_i = i;
                cellDetails[i - 1][j - 1].parent_j = j;
                printf("The destination cell is found6\n");
                tracePath(cellDetails, dest);
                foundDestination = true;
                pathfindingCompleted = true; //Debug
                return;
            }

            // If the successor is already on the closed list or if it is blocked, then ignore it.
            // Else do the following:
            else if (closedList[i - 1][j - 1] == false && isUnBlocked(maze, i, j, i - 1, j - 1) == true)
            {
                gNew = cellDetails[i][j].g + 1.414;
                hNew = calculateHeuristicValue(i - 1, j - 1, dest);
                fNew = gNew + hNew;

                // If it isn’t on the open list, add it to the open list, make the current square the parent of this square and 
                //record the f, g, and h costs of the square cell.
                //                OR
                // If it is on the open list already, check to see if this path to that square is better, using 'f' cost as the measure.
                if (cellDetails[i - 1][j - 1].f == FLT_MAX || cellDetails[i - 1][j - 1].f > fNew)
                {
                    openList.insert(make_pair(fNew, make_pair(i - 1, j - 1)));

                    // Update the details of this cell.
                    cellDetails[i - 1][j - 1].f = fNew;
                    cellDetails[i - 1][j - 1].g = gNew;
                    cellDetails[i - 1][j - 1].h = hNew;
                    cellDetails[i - 1][j - 1].parent_i = i;
                    cellDetails[i - 1][j - 1].parent_j = j;
                }
            }
        }

        //----------- 7th Successor (South-East) ------------

        // Only process this cell if this is a valid one.
        if (isValid(i + 1, j + 1) == true)
        {
            // If the destination cell is the same as the current successor.
            if (isDestination(i + 1, j + 1, dest) == true)
            {
                // Set the Parent of the destination cell.
                cellDetails[i + 1][j + 1].parent_i = i;
                cellDetails[i + 1][j + 1].parent_j = j;
                printf("The destination cell is found7\n");
                tracePath(cellDetails, dest);
                foundDestination = true;
                pathfindingCompleted = true; //Debug
                return;
            }

            // If the successor is already on the closed list or if it is blocked, then ignore it.
            // Else do the following:
            else if (closedList[i + 1][j + 1] == false && isUnBlocked(maze, i, j, i + 1, j + 1) == true)
            {
                gNew = cellDetails[i][j].g + 1.414;
                hNew = calculateHeuristicValue(i + 1, j + 1, dest);
                fNew = gNew + hNew;

                // If it isn’t on the open list, add it to the open list, make the current square the parent of this square and 
                //record the f, g, and h costs of the square cell.
                //                OR
                // If it is on the open list already, check to see if this path to that square is better, using 'f' cost as the measure.
                if (cellDetails[i + 1][j + 1].f == FLT_MAX || cellDetails[i + 1][j + 1].f > fNew)
                {
                    openList.insert(make_pair(fNew, make_pair(i + 1, j + 1)));

                    // Update the details of this cell:
                    cellDetails[i + 1][j + 1].f = fNew;
                    cellDetails[i + 1][j + 1].g = gNew;
                    cellDetails[i + 1][j + 1].h = hNew;
                    cellDetails[i + 1][j + 1].parent_i = i;
                    cellDetails[i + 1][j + 1].parent_j = j;
                }
            }
        }

        //----------- 8th Successor (South-West) ------------

        // Only process this cell if this is a valid one.
        if (isValid(i + 1, j - 1) == true)
        {
            // If the destination cell is the same as the current successor.
            if (isDestination(i + 1, j - 1, dest) == true)
            {
                // Set the Parent of the destination cell.
                cellDetails[i + 1][j - 1].parent_i = i;
                cellDetails[i + 1][j - 1].parent_j = j;
                printf("The destination cell is found8\n");
                tracePath(cellDetails, dest);
                foundDestination = true;
                pathfindingCompleted = true; //Debug
                return;
            }

            // If the successor is already on the closed list or if it is blocked, then ignore it.
            // Else do the following:
            else if (closedList[i + 1][j - 1] == false && isUnBlocked(maze, i, j, i + 1, j - 1) == true)
            {
                gNew = cellDetails[i][j].g + 1.414;
                hNew = calculateHeuristicValue(i + 1, j - 1, dest);
                fNew = gNew + hNew;

                // If it isn’t on the open list, add it to the open list, make the current square the parent of this square and 
                //record the f, g, and h costs of the square cell.
                //                OR
                // If it is on the open list already, check to see if this path to that square is better, using 'f' cost as the measure.
                if (cellDetails[i + 1][j - 1].f == FLT_MAX || cellDetails[i + 1][j - 1].f > fNew)
                {
                    openList.insert(make_pair(fNew, make_pair(i + 1, j - 1)));

                    // Update the details of this cell.
                    cellDetails[i + 1][j - 1].f = fNew;
                    cellDetails[i + 1][j - 1].g = gNew;
                    cellDetails[i + 1][j - 1].h = hNew;
                    cellDetails[i + 1][j - 1].parent_i = i;
                    cellDetails[i + 1][j - 1].parent_j = j;
                }
            }
        }
    }

    // When the destination cell is not found and the open list is empty, then we conclude that we failed to reach the destination cell.
    // This may happen when there is no way to destination cell (due to wall placement or unknown walls).
    if (foundDestination == false && !pathfindingCompleted) //Debug
        printf("Failed to find the Destination Cell\n");

    return;
}

// Driver program to test above function.
void a_star::step() {
    /* Description of the Grid-
     1--> The cell is not blocked
     0--> The cell is blocked    */
    array<array<Tile,ROW>,COL> maze = {{
        {0b01011010, 0b01011001, 0b10011001, 0b10011001, 0b01011001, 0b10011001, 0b10011001, 0b01101001, 0b01101010, 0b01011010, 0b01011001, 0b01101001, 0b01101010}, 
        {0b01100110, 0b01100110, 0b01101010, 0b01011010, 0b10100101, 0b01011010, 0b10011001, 0b10010101, 0b10010101, 0b10100101, 0b01100110, 0b10010110, 0b10100101},
        {0b01100110, 0b10010110, 0b10100101, 0b01100110, 0b10011010, 0b01100101, 0b01011010, 0b10011001, 0b10011001, 0b10011001, 0b01100101, 0b01011010, 0b10101001},
        {0b10010110, 0b01011001, 0b10101001, 0b10010110, 0b01101001, 0b01100110, 0b01100110, 0b10011010, 0b01011001, 0b01101001, 0b01100110, 0b10010110, 0b01101001},
        {0b01011010, 0b10100101, 0b01011010, 0b01101001, 0b01100110, 0b01100110, 0b10010110, 0b01101001, 0b01100110, 0b10100110, 0b01100110, 0b01011010, 0b10100101},
        {0b10100110, 0b01011010, 0b10100101, 0b10010110, 0b10100101, 0b10010110, 0b10011001, 0b10100101, 0b10010110, 0b10011001, 0b01100101, 0b01100110, 0b01101010},
        {0b10011010, 0b01100101, 0b01011010, 0b01101001, 0b01011010, 0b10011001, 0b01101001, 0b01011010, 0b10011001, 0b10011001, 0b10100101, 0b01010110, 0b01100101},
        {0b01011010, 0b01100101, 0b10100110, 0b10010110, 0b10010101, 0b01011001, 0b10100101, 0b01100110, 0b10011010, 0b01011001, 0b01011001, 0b10100101, 0b01100110},
        {0b01100110, 0b10010110, 0b01011001, 0b10011001, 0b01101001, 0b01100110, 0b01011010, 0b01100101, 0b01011010, 0b01100101, 0b01010110, 0b01101001, 0b01100110},
        {0b10010110, 0b10101001, 0b01100110, 0b10011010, 0b01100101, 0b01010110, 0b01100101, 0b10100110, 0b01010110, 0b10100101, 0b01100110, 0b10100110, 0b01100110},
        {0b01011010, 0b10011001, 0b01100101, 0b01011010, 0b01010101, 0b01100101, 0b01010110, 0b10011001, 0b10010101, 0b10101001, 0b10010110, 0b10011001, 0b01100101},
        {0b01100110, 0b10011010, 0b01100101, 0b10010110, 0b01100101, 0b01100110, 0b10010110, 0b01011001, 0b01101001, 0b10011010, 0b01101001, 0b01011010, 0b01100101},
        {0b10010110, 0b10011001, 0b10010101, 0b10011001, 0b10100101, 0b10010110, 0b10011001, 0b10100101, 0b10010110, 0b10011001, 0b10100101, 0b10010110, 0b10100101},
        }};

    // Source is the left-most bottom-most corner.
    Pair src = make_pair(0, 0);

    // Destination is the right-most top-most corner.
    Pair dest = make_pair(12, 12);

    aStarSearch(maze, src, dest);
    
    // int a = 0;
    // while (true) {
    //     if (a > 1000000) {
    //         a = 0;
    //     }
    //     a++;
    // }
}
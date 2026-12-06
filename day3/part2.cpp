#include <iostream>
#include <vector>
#include <fstream>
#include <string>

int GRID_SIZE; 
int amountSquares { 0 };

bool treeInBounds(std::pair<int,int>& tree) {
   return (tree.first >= 0 && tree.first < GRID_SIZE && tree.second >= 0 && tree.second < GRID_SIZE);
}

bool treeExists(std::pair<int,int>& tree, std::vector<std::vector<char>>& rows) {
   return (rows[tree.first][tree.second] == '#');
}

// third tree is found from the first tree
std::pair<int,int> possibleThirdTree(std::pair<int,int>& firstTree, std::pair<int,int>& secondTree, int sign) {
   int row { firstTree.first + sign*(secondTree.second - firstTree.second) };
   int col { firstTree.second - sign*(secondTree.first - firstTree.first)};

   return std::pair<int,int> {row,col};
}

// fourth tree is found by traversing in the same direction as when finding third tree, but starting from the second tree
std::pair<int,int> possibleFourthTree(std::pair<int,int>& firstTree, std::pair<int,int>& secondTree, int sign) {
   int row { secondTree.first + sign*(secondTree.second - firstTree.second) };
   int col { secondTree.second - sign*(secondTree.first - firstTree.first)};

   return std::pair<int,int> {row,col};
}

/**
 *    two trees make up one side of a square, there exists two possible squares (Sq1 and Sq2) that have that side - one in each direction. direction is either 1 or -1
 */
void checkSquares(std::pair<int,int> firstTree, std::pair<int,int> secondTree, std::vector<std::vector<char>>& rows) {
   bool thirdTreeSquare1Exists {};
   bool fourthTreeSquare1Exists {};

   std::pair<int,int> thirdTreeSq1 = possibleThirdTree(firstTree, secondTree, 1);
   if (treeInBounds(thirdTreeSq1) && treeExists(thirdTreeSq1, rows)) {
      thirdTreeSquare1Exists = true;
   }

   std::pair<int,int> fourthTreeSq1 = possibleFourthTree(firstTree, secondTree, 1);
   if (treeInBounds(fourthTreeSq1) && treeExists(fourthTreeSq1, rows)) {
      fourthTreeSquare1Exists = true;
   }

   if (thirdTreeSquare1Exists && fourthTreeSquare1Exists) {
      amountSquares++;
   }

   bool thirdTreeSquare2Exists {};
   bool fourthTreeSquare2Exists {};

   std::pair<int,int> thirdTreeSq2 = possibleThirdTree(firstTree, secondTree, -1);
   if (treeInBounds(thirdTreeSq2) && treeExists(thirdTreeSq2, rows)) {
      thirdTreeSquare2Exists = true;
   }

   std::pair<int,int> fourthTreeSq2 = possibleFourthTree(firstTree, secondTree, -1);
   if (treeInBounds(fourthTreeSq2) && treeExists(fourthTreeSq2, rows)) {
      fourthTreeSquare2Exists = true;
   }

   if (thirdTreeSquare2Exists && fourthTreeSquare2Exists) {
      amountSquares++;
   }
}

int main() {
   std::ifstream inf { "input.txt" };
   std::string input { };
   std::vector<std::vector<char>> rows { };
   
   for (int row { 0 }; inf >> input; ++row) {
      rows.push_back(std::vector<char> {input.begin(), input.end()});
   }

   GRID_SIZE = rows.size(); 

   std::pair<int,int> firstTree {};
   std::pair<int,int> secondTree {};

   // finding first tree
   for (auto fRow { 0 }; fRow < GRID_SIZE; ++fRow) {
      for (auto fCol { 0 }; fCol < GRID_SIZE; ++fCol) {
         if (rows[fRow][fCol] == '#') {
            firstTree.first = fRow;
            firstTree.second = fCol;

            // checking every tree after that, then calling checkSquares to check both possible squares for those two trees
            for (auto sRow { 0 }; sRow < GRID_SIZE; ++sRow) {
               for (auto sCol { 0 }; sCol < GRID_SIZE; ++sCol) {
                  if (rows[sRow][sCol] == '#' && (!(sRow == fRow && sCol == fCol))) {
                        secondTree.first = sRow;
                        secondTree.second = sCol;
                        checkSquares(firstTree, secondTree, rows);  
                  }
               }
            }
            /*
                  every "second tree" searched, we now set first tree to '.'
                  since we have checked every possible square this tree can make
            */
            rows[fRow][fCol] = '.';
         }
      }
   }
      
   // every square is found twice (the two near corners of the first tree), we divide result by 2
   std::cout << "amount squares: " << amountSquares / 2 << '\n';

   return 0;
}
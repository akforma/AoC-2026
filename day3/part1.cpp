#include <iostream>
#include <vector>
#include <fstream>
#include <string>

int main() {
   std::ifstream inf { "input.txt" };
   std::string input { };
   std::vector<std::vector<char>> rows { };
   
   for (int row { 0 }; inf >> input; ++row) {
      rows.push_back(std::vector<char> {input.begin(), input.end()});
   }

   int ROW_SIZE = rows.size();
   int squares { 0 };

   for (auto row = 0; row < ROW_SIZE-1; ++row) {
      for (auto col = 0; col < ROW_SIZE-1; ++col) {
         if (rows[row][col] == '#') {
            // j is the current column we are checking, we check every position to the right of col in the current row
            for (auto j = col+1; (j < ROW_SIZE) && (row+(j-col) < ROW_SIZE); ++j) {
               // j-col is the distance from col to j, i.e. the length of a side in the square
               if ((rows[row][j] == '#') && (rows[row+(j-col)][col] == '#') && (rows[row+(j-col)][j] == '#')) {
                  squares++;
               }
            }
         }   
      }
   }

   std::cout << squares << '\n';
   return 0;
}
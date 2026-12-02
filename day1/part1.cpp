#include <iostream>
#include <fstream>
#include <algorithm>
#include <array>

int main() {
   std::ifstream inf { "input.txt" };
   int input {};
   std::array<int,1000> arr { };

   while (inf >> input) {
      arr[input]++;
   }

   int product { 1 };

   for (int i=0; i<3; ++i) {
      int* max { std::max_element(arr.begin(), arr.end()) };
      product *= std::distance(arr.begin(), max);
      *max = 0;
   }

   std::cout << product << '\n';

   return 0;
}
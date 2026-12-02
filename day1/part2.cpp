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

   for (int i=0; i<1000; ++i) {
      if (arr[i] == 0) arr[i] = 1000;
   }

   int product { 1 };

   for (int i=0; i<3; ++i) {
      int* min { std::min_element(arr.begin(), arr.end()) };
      product *= std::distance(arr.begin(), min);
      *min = 1000;
   }

   std::cout << product << '\n';

   return 0;
}
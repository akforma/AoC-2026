#include <iostream>
#include <string>
#include <fstream>
#include <algorithm>

enum Colors {
   color_red,
   color_orange,
   color_yellow,
   color_green,
   color_blue,
   color_violet,
   color_err,
};

int steps(Colors from, Colors to) {
   if (from == to) return 6;
   else return (to - from + 6) % 6;
}

Colors charToColor(char c) {
   switch (c) {
   case 'r':
      return color_red;
   case 'o':
      return color_orange;
   case 'y':
      return color_yellow;
   case 'g':
      return color_green;
   case 'b':
      return color_blue;
   case 'v':
      return color_violet;
   }

   return color_err;
}

int main()  {
   std::ifstream inf { "input.txt" };
   std::string input { };
   std::getline(inf, input);

   auto countRed { std::count(input.begin(),input.end(),'r') };
   auto countViolet { std::count(input.begin(),input.end(),'v') };
   auto countBlue { std::count(input.begin(),input.end(),'b') };
   auto countGreen { std::count(input.begin(),input.end(),'g') };
   auto countYellow { std::count(input.begin(),input.end(),'y') };
   auto countOrange { std::count(input.begin(),input.end(),'o') };

   std::string newInstructions {  };
   newInstructions
      .append(countRed, 'r')
      .append(countViolet,'v')
      .append(countBlue,'b')
      .append(countGreen,'g')
      .append(countYellow, 'y')
      .append(countOrange, 'o');

   int stepsToCurrInstruction { };
   Colors pos { color_red };
   int totalDistance { 0 };

   for (auto currInstruction = newInstructions.begin(); currInstruction!=newInstructions.end(); ++currInstruction) {
      stepsToCurrInstruction = steps(pos, charToColor(*currInstruction));
      totalDistance += stepsToCurrInstruction;
      pos = charToColor(*currInstruction);
   }

   std::cout << totalDistance << '\n';

   return 0;
}
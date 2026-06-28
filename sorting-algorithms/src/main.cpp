#include "sort.hpp"
#include <iostream>
int main() {
  std::vector<int> vector1 = {1, 55, 345, 876, 100, 448, 49, 88, 55, 22, 99};
  bogosort(vector1.begin(), vector1.end());
  for (auto elemnt : vector1) {
    std::cout << elemnt << " ";
  }
}

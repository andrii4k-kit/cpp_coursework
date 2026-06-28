//
// Created by hggda on 07/06/2025.
//

#ifndef TROUBLE_H
#define TROUBLE_H
#include <string>

class Trouble {
  public:
  const int id;

  explicit Trouble(int id);
  ~Trouble();

  std::string toString() const;
};
#endif //TROUBLE_H

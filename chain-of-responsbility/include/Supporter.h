//
// Created by hggda on 12/06/2025.
//
#ifndef SUPPORTER_H
#define SUPPORTER_H

#include "Trouble.h"
#include <string>
#include <iostream>
class Supporter {

public:
  explicit Supporter(const std::string& name);
  virtual ~Supporter();
  void support (const Trouble* trouble) const;
  Supporter* setNext( Supporter* next) ;

protected:
 virtual bool canHandle(const Trouble* trouble) const = 0 ;

private:
  Supporter* m_next;
  std::string name;
  void supported(const Trouble* trouble) const;
  void unsupported(const Trouble* trouble) const;
};

#endif //SUPPORTER_H

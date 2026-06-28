//
// Created by hggda on 17/06/2025.
//
#include "Supporter.h"


Supporter::Supporter(const std::string& name) : name(name), m_next(nullptr) {

}

Supporter::~Supporter() = default;

void Supporter::support(const Trouble* trouble) const {
  if (canHandle(trouble) == true) {
    supported(trouble);
  } else if (m_next != nullptr) {
    m_next->support(trouble);
  } else {
    unsupported(trouble);
  }
}

Supporter* Supporter::setNext( Supporter* next)  {
m_next = next;
  return next;
}

void Supporter::supported(const Trouble* trouble) const{
  std::cout << trouble->toString() << " was handled by " << name <<"." << std::endl;
}

void Supporter::unsupported(const Trouble* trouble) const {
  std::cout << trouble->toString() << " was not handled." << std::endl;
}


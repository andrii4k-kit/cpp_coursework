//
// Created by hggda on 07/06/2025.
//
#ifndef LAZYSUPPORTER_H
#define LAZYSUPPORTER_H

#include <string>
#include "Supporter.h"

class Trouble;

class LazySupporter : public Supporter {
public:
 explicit LazySupporter(const std::string& name);
  ~LazySupporter();

protected:
  bool canHandle( const Trouble* trouble)const override;
};
#endif //LAZYSUPPORTER_H

//
// Created by hggda on 07/06/2025.
//

#ifndef LIMITEDSUPPORTER_H
#define LIMITEDSUPPORTER_H

#include "Supporter.h"
#include <string>
#include "Trouble.h"

class Trouble;

class LimitedSupporter : public Supporter {

  public:
  LimitedSupporter(const std::string& name, const int limit_id);
  ~LimitedSupporter();

  private:
  int limit_id;

  protected:
  bool canHandle( const Trouble* trouble)const override;
};

#endif //LIMITEDSUPPORTER_H

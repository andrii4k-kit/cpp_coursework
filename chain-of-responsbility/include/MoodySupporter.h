//
// Created by hggda on 07/06/2025.
//
#ifndef MOODYSUPPORTER_H
#define MOODYSUPPORTER_H

#include "Supporter.h"
#include <string>
#include "Trouble.h"

class Trouble;

class MoodySupporter : public Supporter {
  public:
    explicit MoodySupporter(const std::string& name);
     ~MoodySupporter();

  protected:
  bool canHandle( const Trouble* trouble)const override;

};
#endif //MOODYSUPPORTER_H

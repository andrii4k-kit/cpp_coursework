//
// Created by hggda on 07/06/2025.
//

#ifndef SPECIALSUPPORTER_H
#define SPECIALSUPPORTER_H

#include "Supporter.h"
#include <string>
#include "Trouble.h"

class Trouble;

class SpecialSupporter : public Supporter {
  private:
    const int target_id;

  public:
 explicit  SpecialSupporter( const std::string& name, const int target_id);
   ~SpecialSupporter();

  protected:
   bool canHandle( const Trouble* trouble)const override;

};
#endif //SPECIALSUPPORTER_H

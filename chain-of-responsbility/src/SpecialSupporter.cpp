//
// Created by hggda on 17/06/2025.
//
#include "SpecialSupporter.h"

SpecialSupporter::SpecialSupporter( const std::string& name, const int target_id) : Supporter(name), target_id(target_id) {

};
SpecialSupporter::~SpecialSupporter() = default;

bool SpecialSupporter::canHandle(const Trouble* trouble)const {

  if (trouble->id == target_id) {
    return true;
  } else {
    return false;
  }
}
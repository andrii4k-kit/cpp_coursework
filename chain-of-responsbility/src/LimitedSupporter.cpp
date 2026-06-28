//
// Created by hggda on 17/06/2025.
//
#include "LimitedSupporter.h"

LimitedSupporter::LimitedSupporter(const std::string& name, const int limit_id): Supporter(name), limit_id(limit_id) {

};

LimitedSupporter::~LimitedSupporter() = default;

bool LimitedSupporter::canHandle(const Trouble* trouble)const {
  if (trouble->id < 5) {
    return true;
  } else {
    return false;
  }
}
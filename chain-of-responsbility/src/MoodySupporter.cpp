//
// Created by hggda on 17/06/2025.
//
#include "MoodySupporter.h"
#include "Trouble.h"

MoodySupporter::MoodySupporter(const std::string& name) : Supporter(name) {

};

MoodySupporter::~MoodySupporter() = default;

bool MoodySupporter::canHandle(const Trouble* trouble) const {

  if (trouble->id % 2 == 1) {
    return true;
  } else {
    return false;
  }
}
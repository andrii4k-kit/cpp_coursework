//
// Created by hggda on 17/06/2025.
//

#include "LazySupporter.h"

LazySupporter::LazySupporter(const std::string& name) : Supporter(name) {

};

LazySupporter::~LazySupporter() = default;

bool LazySupporter::canHandle(const Trouble* trouble)const{
  return false;
}
//
// Created by hggda on 17/06/2025.
//
#include <Trouble.h>
#include <iostream>

Trouble::Trouble(int id): id(id) {

 }

Trouble::~Trouble() = default;

std::string Trouble::toString() const {
return "[Trouble " + std::to_string(id) + "]";
}


#pragma once
#include <string>
#include "world.h"

bool saveWorld(const World &w, const std::string &path);
bool loadWorld(World &w, const std::string &path);

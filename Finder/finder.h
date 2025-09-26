#pragma once

#include <vector>
#include <string>
#include <iostream>
#include <iterator>
#include <regex>
#include <boost/locale.hpp>
#include <boost/locale/conversion.hpp>
#include "../Spider/src/DB/database.h"

std::vector<std::string> finder(std::string inSeachString, Database& DB);
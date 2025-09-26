#pragma once

#include <iostream>
#include <string.h>
#include <set>
#include <map>
#include <exception>
#include <regex>
#include <iterator>
#include <vector>

#include "../HttpClient/client.h"
#include "../ParserHTML/parser_html.h"
#include "../DB/database.h"



std::set<std::string> indexator(Database& DB, std::string inLink);
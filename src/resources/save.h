#pragma once

#include <string>
#include <vector>

struct Game;

namespace saves {

bool save(const std::string& filename, const Game& game);
bool load(const std::string& filename, Game& game);

// Quick-access binary copy written to data/tmp/current.sav.
bool loadQuick(Game& game);
bool hasQuick();

bool exists(const std::string& filename);
// Exact filenames, including the .sav suffix.
std::vector<std::string> list();

} // namespace saves

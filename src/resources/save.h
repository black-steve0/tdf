#pragma once

#include <string>
#include <vector>

struct Game;
namespace cereal { class BinaryInputArchive; }

namespace saves {

// Version 2 archives omit motion buffers and timers.
bool isVersion2Archive(const cereal::BinaryInputArchive& archive);

template <class Archive>
constexpr bool isVersion2Archive(const Archive&) { return false; }

bool hasCameraState(const cereal::BinaryInputArchive& archive);

template <class Archive>
constexpr bool hasCameraState(const Archive&) { return true; }

bool save(const std::string& filename, const Game& game);
bool load(const std::string& filename, Game& game);

// Quick-access binary copy written to data/tmp/current.sav.
bool loadQuick(Game& game);
bool hasQuick();

bool exists(const std::string& filename);
// Exact filenames, including the .sav suffix.
std::vector<std::string> list();

} // namespace saves

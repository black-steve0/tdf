#include "save.h"

#include <cereal/archives/binary.hpp>
#include <cereal/types/vector.hpp>
#include <cereal/types/string.hpp>

#include "game.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <system_error>

namespace saves {
namespace {

namespace fs = std::filesystem;

fs::path saves_dir = fs::current_path() / "data" / "saves";
fs::path tmp_dir = fs::current_path() / "data" / "tmp";
fs::path quick_file = tmp_dir / "current.sav";

constexpr char kMagic[4] = {'T', 'D', 'S', 'G'};
constexpr int kVersion = 1;

fs::path savePath(const std::string& filename) {
	const fs::path name(filename);
	if (name.empty() || name != name.filename() || name == "." || name == "..")
		return {};
	return saves_dir / (filename.ends_with(".sav") ? filename : filename + ".sav");
}

template <typename T>
void writePod(std::ostream& out, const T& value) {
	out.write(reinterpret_cast<const char*>(&value), sizeof(T));
}

template <typename T>
bool readPod(std::istream& in, T& value) {
	return static_cast<bool>(
		in.read(reinterpret_cast<char*>(&value), sizeof(T)));
}

bool writeArchive(const fs::path& path, const Game& game) {
	std::error_code error;
	fs::create_directories(path.parent_path(), error);

	std::ofstream out(path, std::ios::binary | std::ios::trunc);
	if (!out.is_open())
		return false;

	out.write(kMagic, sizeof(kMagic));
	writePod(out, kVersion);

	try {
		cereal::BinaryOutputArchive archive(out);
		archive(game);
	} catch (const std::exception&) {
		return false;
	}

	out.flush();
	return static_cast<bool>(out);
}

bool readArchive(const fs::path& path, Game& game) {
	std::ifstream in(path, std::ios::binary);
	if (!in.is_open())
		return false;

	char magic[4];
	if (!readPod(in, magic) || !std::equal(magic, magic + 4, kMagic))
		return false;

	int version = 0;
	if (!readPod(in, version) || version != kVersion)
		return false;

	try {
		cereal::BinaryInputArchive archive(in);
		archive(game);
	} catch (const std::exception&) {
		return false;
	}

	return true;
}

} // namespace

bool save(const std::string& filename, const Game& game) {
	const fs::path path = savePath(filename);
	if (path.empty() || !writeArchive(path, game))
		return false;

	writeArchive(quick_file, game);
	return true;
}

bool load(const std::string& filename, Game& game) {
	const fs::path path = savePath(filename);
	if (path.empty() || !readArchive(path, game))
		return false;

	writeArchive(quick_file, game);
	return true;
}

bool loadQuick(Game& game) {
	return readArchive(quick_file, game);
}

bool hasQuick() {
	std::error_code error;
	return fs::exists(quick_file, error);
}

bool exists(const std::string& filename) {
	std::error_code error;
	return fs::exists(savePath(filename), error);
}

std::vector<std::string> list() {
	std::vector<std::string> result;
	std::error_code error;
	for (fs::directory_iterator it(saves_dir, error), end; !error && it != end;
	     it.increment(error)) {
		const auto filename = it->path().filename().string();
		std::error_code entryError;
		if (filename.ends_with(".sav") && it->is_regular_file(entryError))
			result.push_back(filename);
	}

	std::sort(result.begin(), result.end());
	return result;
}

} // namespace saves

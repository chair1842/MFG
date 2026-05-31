#include "map.h"
#include <raylib.h>
#include <fstream>

using namespace MFG::Map;

bool MMap::load(const std::string& path) {
	std::ifstream f(path);
	if (!f.is_open()) {
		TraceLog(LOG_ERROR, "MAP: could not open %s", path.c_str());
		return false;
	}

	*this = MMap{};  // reset

	std::string line;
	int y = 0;
	while (std::getline(f, line) && y < MFG::Map::MAX_H) {
		int x = 0;
		for (char c : line) {
			if (x >= MFG::Map::MAX_W) {
				break;
			}

			Tile& t = tiles[y][x];
			switch (c) {
				case '.':
					t.ttype = TileType::FLOOR;
					break;
				case '#':
					t.ttype = TileType::WALL;
					break;
				case 'S':
					t.ttype = TileType::SOCKET;
					break;
				default:
					t.ttype = TileType::EMPTY;
					break;
			}

			if (x + 1 > width) {
				width = x + 1;
			}
			x++;
		}
		y++;
	}
	height = y;

	TraceLog(LOG_INFO, "MAP: loaded %s (%dx%d)", path.c_str(), width, height);
	return true;
}

Tile* MMap::get(int x, int y) {
	if (x < 0 || x >= width || y < 0 || y >= height) return nullptr;
	return &tiles[y][x];
}

const Tile* MMap::get(int x, int y) const {
	if (x < 0 || x >= width || y < 0 || y >= height) return nullptr;
	return &tiles[y][x];
}

void MMap::draw() const {
	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			const Tile& t = tiles[y][x];
			int px = x * TILE_PX_SIZE;
			int py = y * TILE_PX_SIZE;

			Color color;
			switch (t.ttype) {
			case TileType::FLOOR:
				color = { 45, 45, 50, 255 };
				break;
			case TileType::WALL:
				color = { 80, 80, 90, 255 };
				break;
			case TileType::SOCKET:
				color = { 255, 220, 50, 255 };
				break;
			case TileType::EMPTY:
			default:
				color = { 20, 20, 22, 255 };
				break;
			}

			DrawRectangle(px, py, TILE_PX_SIZE, TILE_PX_SIZE, color);
			DrawRectangleLines(px, py, TILE_PX_SIZE, TILE_PX_SIZE, { 0, 0, 0, 40 });
		}
	}
}
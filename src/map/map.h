#pragma once
#include <cstdint>
#include <string>

namespace MFG {
	namespace Map {
		constexpr int MAX_H = 128;
		constexpr int MAX_W = 128;
		constexpr int TILE_PX_SIZE = 32;

		enum class TileType {
			EMPTY,
			FLOOR,
			WALL,
			SOCKET,
		};

		enum class TileOwner {
			NEUTRAL,
			TGREY, // player
			TRED, // enemy
		};

		struct Tile {
			MFG::Map::TileType ttype = MFG::Map::TileType::EMPTY;
			int building = 0;
			MFG::Map::TileOwner towner = MFG::Map::TileOwner::NEUTRAL;
			bool powered = false;
			double power = 0;
			int hp = 0;
		};

		struct MMap {
			Tile tiles[MAX_H][MAX_W] = {};
			int width = 0;
			int height = 0;

			bool load(const std::string& path);
			void draw() const;
			Tile* get(int x, int y);
			const Tile* get(int x, int y) const;
		};
	};
};
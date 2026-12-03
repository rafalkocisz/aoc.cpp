#include "aoc.h"

#ifdef AOC_TEST_SOLUTION
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"
#endif

using namespace fmt;
using namespace aoc;
using namespace std;

constexpr char tree = '#';

bool isSquare(const BoundedGrid2D<char>& map,
              size_t x, size_t y, size_t size)
{
	AOC_ASSERT(x + size-1 < map.width() &&
	           y + size-1 < map.height());

	return map.cell(x         , y         ) == tree &&
	       map.cell(x + size-1, y         ) == tree &&
	       map.cell(x         , y + size-1) == tree &&
	       map.cell(x + size-1, y + size-1) == tree;
}

int numSquares(const BoundedGrid2D<char>& map)
{
	size_t size = min(map.width(), map.height());
	int n = 0;

	while(size >= 2)
	{
		const size_t maxX = map.width()-size+1;

		for(size_t x=0; x<maxX; ++x)
		{
			const size_t maxY = map.height()-size+1;

			for(size_t y=0; y<maxY; ++y)
			{
				if(isSquare(map, x, y, size))
					++n;
			}
		}

		--size;
	}

	return n;
}

bool isRotatedSquare(const BoundedGrid2D<char>& map,
                     size_t x, size_t y, size_t size, size_t rot)
{
	AOC_ASSERT(x + size-1 < map.width() &&
	           y + size-1 < map.height() &&
	           rot <= size-2);

	return map.cell(x          + rot, y               ) == tree &&
	       map.cell(x + size-1      , y          + rot) == tree &&
	       map.cell(x               , y + size-1 - rot) == tree &&
	       map.cell(x + size-1 - rot, y + size-1      ) == tree;
}

int numRotatedSquares(const BoundedGrid2D<char>& map)
{
	size_t size = min(map.width(), map.height());
	int n = 0;

	while(size >= 2)
	{
		const size_t maxX = map.width()-size+1;

		for(size_t x=0; x<maxX; ++x)
		{
			const size_t maxY = map.height()-size+1;

			for(size_t y=0; y<maxY; ++y)
			{
				if(isSquare(map, x, y, size))
					++n;

				const int maxRot = size-2;

				for(int rot=1; rot<=maxRot; ++rot)
					if(isRotatedSquare(map, x, y, size, rot))
						++n;
			}
		}

		--size;
	}

	return n;
}

#ifdef AOC_TEST_SOLUTION

TEST_CASE("isSquare")
{
	const vector<string> lines =
	{
		"#...#",
		".....",
		".....",
		".....",
		"#...#",
	};

	BoundedGrid2D<char> map(lines);
	CHECK( isSquare(map, 0, 0, 5));
	CHECK(!isSquare(map, 0, 0, 4));

	const vector<string> lines2 =
	{
		".#..#",
		".....",
		".....",
		".#..#",
		".....",
	};

	map.reset(lines2);
	CHECK(!isSquare(map, 0, 0, 5));
	CHECK( isSquare(map, 1, 0, 4));

	const vector<string> lines3 =
	{
		".....",
		".....",
		".##..",
		".##..",
		".....",
	};

	map.reset(lines3);
	CHECK(!isSquare(map, 1, 1, 3));
	CHECK( isSquare(map, 1, 2, 2));

	const vector<string> lines4 =
	{
		"#.###",
		".##.#",
		"##.##",
		".#.#.",
		".##.#",
	};

	map.reset(lines4);
	CHECK(!isSquare(map, 0, 0, 5));
	CHECK( isSquare(map, 1, 1, 4));
}

TEST_CASE("numSquares")
{
	const vector<string> lines =
	{
		"#...#",
		".....",
		".....",
		".....",
		"#...#",
	};

	BoundedGrid2D<char> map(lines);
	CHECK(numSquares(map) == 1);

	const vector<string> lines2 =
	{
		".#..#",
		".....",
		".....",
		".#..#",
		".....",
	};

	map.reset(lines2);
	CHECK(numSquares(map) == 1);

	const vector<string> lines3 =
	{
		".....",
		".....",
		".##..",
		".##..",
		".....",
	};

	map.reset(lines3);
	CHECK(numSquares(map) == 1);

	const vector<string> lines4 =
	{
		"#.###",
		".##.#",
		"##.##",
		".#.#.",
		".##.#",
	};

	map.reset(lines4);
	CHECK(numSquares(map) == 1);

	const vector<string> lines5 =
	{
		"#..#",
		".##.",
		".##.",
		"#..#",
	};

	map.reset(lines5);
	CHECK(numSquares(map) == 2);

	const vector<string> lines6 =
	{
		"#...#",
		".....",
		"..#.#",
		".....",
		"#.#.#",
	};

	map.reset(lines6);
	CHECK(numSquares(map) == 2);

	const vector<string> lines7 =
	{
		"#...#..",
		".......",
		"..#...#",
		".......",
		"#...#..",
		".......",
		"..#...#",
	};

	map.reset(lines7);
	CHECK(numSquares(map) == 2);

	const vector<string> lines8 =
	{
		".##..",
		".##.#",
		".....",
		"#.##.",
		"..##.",
	};

	map.reset(lines8);
	CHECK(numSquares(map) == 2);

	const vector<string> lines9 =
	{
		"#.#.#",
		".....",
		"#.#.#",
		".....",
		"#.#.#",
	};

	map.reset(lines9);
	CHECK(numSquares(map) == 5);

	const vector<string> lines10 =
	{
		"#####",
		"#####",
		"#####",
		"#####",
		"#####",
	};

	map.reset(lines10);
	CHECK(numSquares(map) == 30);
}

TEST_CASE("isRotatedSquare")
{
	const vector<string> lines =
	{
		"#...#",
		".....",
		".....",
		".....",
		"#...#",
	};

	BoundedGrid2D<char> map(lines);
	CHECK(isRotatedSquare(map, 0, 0, 5, 0));

	const vector<string> lines2 =
	{
		".#...",
		"....#",
		".....",
		"#....",
		"...#.",
	};

	map.reset(lines2);
	CHECK(isRotatedSquare(map, 0, 0, 5, 1));

	const vector<string> lines3 =
	{
		"..#..",
		".....",
		"#...#",
		".....",
		"..#..",
	};

	map.reset(lines3);
	CHECK(isRotatedSquare(map, 0, 0, 5, 2));

	const vector<string> lines4 =
	{
		"...#.",
		"#....",
		".....",
		"....#",
		".#...",
	};;

	map.reset(lines4);
	CHECK(isRotatedSquare(map, 0, 0, 5, 3));

	const vector<string> lines5 =
	{
		"#.#",
		"...",
		"#.#",
	};

	map.reset(lines5);
	CHECK(isRotatedSquare(map, 0, 0, 3, 0));

	const vector<string> lines6 =
	{
		".#.",
		"#.#",
		".#.",
	};

	map.reset(lines6);
	CHECK(isRotatedSquare(map, 0, 0, 3, 1));
}

TEST_CASE("numRotatedSquares")
{
	const vector<string> lines =
	{
		"#..#..#",
		".......",
		".......",
		"#..#..#",
		".......",
		".......",
		"#..#..#",
	};

	BoundedGrid2D<char> map(lines);
	CHECK(numRotatedSquares(map) == 6);

	const vector<string> lines2 =
	{
		"..#....",
		"....#..",
		".#....#",
		"...#...",
		"#....#.",
		"..#....",
		"....#..",
	};

	map.reset(lines2);
	CHECK(numRotatedSquares(map) == 6);

	const vector<string> lines3 =
	{
		"#.###",
		".##.#",
		"##.##",
		".#.#.",
		".##.#",
	};

	map.reset(lines3);
	CHECK(numRotatedSquares(map) == 5);

	const vector<string> lines4 =
	{
		"#######",
		"#######",
		"#######",
		"#######",
		"#######",
		"#######",
		"#######",
	};

	map.reset(lines4);
	CHECK(numRotatedSquares(map) == 196);
}

#else // #ifdef AOC_TEST_SOLUTION

class FoggyForest : public PuzzleSolution<int>
{
private:
	void processInput(const string& puzzleInputFilePath) override;
	int answer1() override;
	int answer2() override;

private:
	BoundedGrid2D<char> map_;
};

void FoggyForest::processInput(const string& puzzleInputFilePath)
{
	PuzzleSolution::processInput(puzzleInputFilePath);

	map_.reset(input());
}

int FoggyForest::answer1()
{
	return numSquares(map_);
}

int FoggyForest::answer2()
{
	return numRotatedSquares(map_);
}

int main(int argc, char* argv[])
{
	return FoggyForest().run((argc > 1) ? argv[1] : "202603.txt");
}

#endif // #ifdef AOC_TEST_SOLUTION

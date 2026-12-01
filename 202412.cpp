#include "aoc.h"

#ifdef AOC_TEST_SOLUTION
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"
#endif

#define FMT_HEADER_ONLY
#include "fmt/format.h"

using namespace fmt;
using namespace aoc;
using namespace std;

void findRegion(const BoundedGrid2D<char>& gardenPlotMap,
                BoundedGrid2D<char>& gardenPlotMapRegionInfo,
                const Point2uz& startPosition,
                vector<Point2uz>& region)
{
	AOC_ASSERT(gardenPlotMapRegionInfo.cell(startPosition) == '.');

	BoundedGrid2D<char>::ConstAdjacentNeighbors neighbors
		= gardenPlotMap.constAdjacentNeighbors(startPosition.x_,
		                                       startPosition.y_);

	region.push_back(startPosition);
	gardenPlotMapRegionInfo.setCell(startPosition, 'X');

	char plantType = gardenPlotMap.cell(startPosition);

	for(size_t i=0; i<neighbors.count(); ++i)
	{
		if((neighbors[i] == plantType) &&
		   (gardenPlotMapRegionInfo.cell(neighbors.position(i)) == '.'))
		{
			findRegion(gardenPlotMap,
			           gardenPlotMapRegionInfo,
			           neighbors.position(i),
			           region);
		}
	}
}

void findRegions(const BoundedGrid2D<char>& gardenPlotMap,
                vector<vector<Point2uz>>& regions)
{
	const size_t w = gardenPlotMap.width();
	const size_t h = gardenPlotMap.height();

	BoundedGrid2D<char> gardenPlotMapRegionInfo(w, h, '.');

	for(size_t y=0; y<h; ++y)
	{
		for(size_t x=0; x<w; ++x)
		{
			if(gardenPlotMapRegionInfo.cell(x, y) == '.')
			{
				vector<Point2uz> region;

				findRegion(gardenPlotMap,
				           gardenPlotMapRegionInfo,
				           Point2uz(x, y),
				           region);

				regions.push_back(region);
			}
		}
	}
}

inline bool regionIncludesPosition(const vector<Point2uz>& region,
                                   const Point2uz& position)
{
	return find(region.begin(), region.end(), position) != region.end();
}

inline size_t calculateRegionArea(const vector<Point2uz>& region)
{
	return region.size();
}

size_t calculateRegionPerimeter(const vector<Point2uz>& region,
                                const BoundedGrid2D<char>& gardenPlotMap)
{

	size_t perimeter = 0;

	const size_t numPos = region.size();

	for(const auto& pos : region)
	{
		BoundedGrid2D<char>::ConstAdjacentNeighbors neighbors
			= gardenPlotMap.constAdjacentNeighbors(pos.x_, pos.y_);

		perimeter += BoundedGrid2D<char>::ConstAdjacentNeighbors::maxCount
			- neighbors.count();

		for(size_t i=0; i<neighbors.count(); ++i)
			if(!regionIncludesPosition(region, neighbors.position(i)))
				++perimeter;
	}

	return perimeter;
}

size_t calculateRegionFencePrice(const vector<Point2uz>& region,
                                 const BoundedGrid2D<char>& gardenPlotMap)
{
	return calculateRegionArea(region) *
	       calculateRegionPerimeter(region, gardenPlotMap);
}

size_t calculateGardenFencePrice(const BoundedGrid2D<char>& gardenPlotMap)
{
	vector<vector<Point2uz>> regions;

	findRegions(gardenPlotMap, regions);

	size_t price = 0;

	for(const auto& region : regions)
		price += calculateRegionFencePrice(region, gardenPlotMap);

	return price;
}

void findRegionBoundingBox(const vector<Point2uz>& region,
                           Point2uz& topLeftPos,
                           Point2uz& bottomRightPos)
{
	AOC_ASSERT(region.size() > 0);

	topLeftPos = region[0];
	bottomRightPos = region[0];

	for(size_t i=1; i<region.size(); ++i)
	{
		if(region[i].x_ < topLeftPos.x_) topLeftPos.x_ = region[i].x_;
		if(region[i].y_ < topLeftPos.y_) topLeftPos.y_ = region[i].y_;
		if(region[i].x_ > bottomRightPos.x_) bottomRightPos.x_ = region[i].x_;
		if(region[i].y_ > bottomRightPos.y_) bottomRightPos.y_ = region[i].y_;
	}
}

void countRegionLineHorizontalSides(size_t posX1, size_t posX2, size_t posY, char regionPlantType,
                                    const BoundedGrid2D<char>& gardenPlotMap)
{
	const bool isTopMapLine = (posY == 0);
	const bool isBottomMapLine = (posY == gardenPlotMap.height()-1);

	bool isGap = (gardenPlotMap.cell(posX1, posY) == regionPlantType);

	size_t numSides = 0;

	for(size_t x=posX1+1; x<=posX2; ++x)
	{
		if(isGap)
		{
			if(gardenPlotMap.cell(x, posY) == regionPlantType)
			{
				isGap = false;
				
				++numSides;
			}
		}
		else
		{
			if(gardenPlotMap.cell(x, posY) != regionPlantType)
			{
				isGap = true;
			}
		}
	}
}

void countRegionHorizontalSides(const vector<Point2uz>& region,
                                Point2uz& topLeftPos,
                                Point2uz& bottomRightPos,
                                const BoundedGrid2D<char>& gardenPlotMap)
{
}

#ifdef AOC_TEST_SOLUTION

TEST_CASE("findRegion")
{
	const vector<string> lines =
	{
		"AAAA",
		"BBCD",
		"BBCC",
		"EEEC",
	};

	BoundedGrid2D<char> gardenPlotMap(lines);
	BoundedGrid2D<char> gardenPlotMapRegionInfo(gardenPlotMap.width(),
	                                            gardenPlotMap.height(),
	                                            '.');
	vector<Point2uz> region;

	findRegion(gardenPlotMap,
	           gardenPlotMapRegionInfo,
	           Point2uz(0, 0),
	           region);

	CHECK(region.size() == 4);
	CHECK(regionIncludesPosition(region, Point2uz(0, 0)));
	CHECK(regionIncludesPosition(region, Point2uz(1, 0)));
	CHECK(regionIncludesPosition(region, Point2uz(2, 0)));
	CHECK(regionIncludesPosition(region, Point2uz(3, 0)));

	for(const auto& pos : region)
		CHECK(gardenPlotMap.cell(pos) == 'A');

	CHECK(gardenPlotMapRegionInfo.toString() == "XXXX\n"
	                                            "....\n"
	                                            "....\n"
	                                            "....\n");

	region.clear();
	findRegion(gardenPlotMap,
	           gardenPlotMapRegionInfo,
	           Point2uz(0, 1),
	           region);

	CHECK(region.size() == 4);
	CHECK(regionIncludesPosition(region, Point2uz(0, 1)));
	CHECK(regionIncludesPosition(region, Point2uz(1, 1)));
	CHECK(regionIncludesPosition(region, Point2uz(0, 2)));
	CHECK(regionIncludesPosition(region, Point2uz(1, 2)));

	for(const auto& pos : region)
		CHECK(gardenPlotMap.cell(pos) == 'B');

	CHECK(gardenPlotMapRegionInfo.toString() == "XXXX\n"
	                                            "XX..\n"
	                                            "XX..\n"
	                                            "....\n");

	region.clear();
	findRegion(gardenPlotMap,
	           gardenPlotMapRegionInfo,
	           Point2uz(2, 1),
	           region);

	CHECK(region.size() == 4);
	CHECK(regionIncludesPosition(region, Point2uz(2, 1)));
	CHECK(regionIncludesPosition(region, Point2uz(2, 2)));
	CHECK(regionIncludesPosition(region, Point2uz(3, 2)));
	CHECK(regionIncludesPosition(region, Point2uz(3, 3)));

	for(const auto& pos : region)
		CHECK(gardenPlotMap.cell(pos) == 'C');

	CHECK(gardenPlotMapRegionInfo.toString() == "XXXX\n"
	                                            "XXX.\n"
	                                            "XXXX\n"
	                                            "...X\n");

	region.clear();
	findRegion(gardenPlotMap,
	           gardenPlotMapRegionInfo,
	           Point2uz(3, 1),
	           region);

	CHECK(region.size() == 1);
	CHECK(regionIncludesPosition(region, Point2uz(3, 1)));

	for(const auto& pos : region)
		CHECK(gardenPlotMap.cell(pos) == 'D');

	CHECK(gardenPlotMapRegionInfo.toString() == "XXXX\n"
	                                            "XXXX\n"
	                                            "XXXX\n"
	                                            "...X\n");

	region.clear();
	findRegion(gardenPlotMap,
	           gardenPlotMapRegionInfo,
	           Point2uz(0, 3),
	           region);

	CHECK(region.size() == 3);
	CHECK(regionIncludesPosition(region, Point2uz(0, 3)));
	CHECK(regionIncludesPosition(region, Point2uz(1, 3)));
	CHECK(regionIncludesPosition(region, Point2uz(2, 3)));

	for(const auto& pos : region)
		CHECK(gardenPlotMap.cell(pos) == 'E');

	CHECK(gardenPlotMapRegionInfo.toString() == "XXXX\n"
	                                            "XXXX\n"
	                                            "XXXX\n"
	                                            "XXXX\n");
}

TEST_CASE("findRegions")
{
	const vector<string> lines =
	{
		"AAAA",
		"BBCD",
		"BBCC",
		"EEEC",
	};

	BoundedGrid2D<char> gardenPlotMap(lines);
	vector<vector<Point2uz>> regions;

	findRegions(gardenPlotMap, regions);

	CHECK(regions.size() == 5);

	CHECK(regions[0].size() == 4);
	CHECK(regionIncludesPosition(regions[0], Point2uz(0, 0)));
	CHECK(regionIncludesPosition(regions[0], Point2uz(1, 0)));
	CHECK(regionIncludesPosition(regions[0], Point2uz(2, 0)));
	CHECK(regionIncludesPosition(regions[0], Point2uz(3, 0)));

	for(const auto& pos : regions[0])
		CHECK(gardenPlotMap.cell(pos) == 'A');

	CHECK(regions[1].size() == 4);
	CHECK(regionIncludesPosition(regions[1], Point2uz(0, 1)));
	CHECK(regionIncludesPosition(regions[1], Point2uz(1, 1)));
	CHECK(regionIncludesPosition(regions[1], Point2uz(0, 2)));
	CHECK(regionIncludesPosition(regions[1], Point2uz(1, 2)));

	for(const auto& pos : regions[1])
		CHECK(gardenPlotMap.cell(pos) == 'B');

	CHECK(regions[2].size() == 4);
	CHECK(regionIncludesPosition(regions[2], Point2uz(2, 1)));
	CHECK(regionIncludesPosition(regions[2], Point2uz(2, 2)));
	CHECK(regionIncludesPosition(regions[2], Point2uz(3, 2)));
	CHECK(regionIncludesPosition(regions[2], Point2uz(3, 3)));

	for(const auto& pos : regions[2])
		CHECK(gardenPlotMap.cell(pos) == 'C');

	CHECK(regions[3].size() == 1);
	CHECK(regionIncludesPosition(regions[3], Point2uz(3, 1)));

	for(const auto& pos : regions[3])
		CHECK(gardenPlotMap.cell(pos) == 'D');

	CHECK(regions[4].size() == 3);
	CHECK(regionIncludesPosition(regions[4], Point2uz(0, 3)));
	CHECK(regionIncludesPosition(regions[4], Point2uz(1, 3)));
	CHECK(regionIncludesPosition(regions[4], Point2uz(2, 3)));

	for(const auto& pos : regions[4])
		CHECK(gardenPlotMap.cell(pos) == 'E');
}

TEST_CASE("calculateRegionArea")
{
	{
		const vector<string> lines =
		{
			"AAAA",
			"BBCD",
			"BBCC",
			"EEEC",
		};

		BoundedGrid2D<char> gardenPlotMap(lines);
		vector<vector<Point2uz>> regions;

		findRegions(gardenPlotMap, regions);

		CHECK(regions.size() == 5);

		CHECK(calculateRegionArea(regions[0]) == 4);
		CHECK(calculateRegionArea(regions[1]) == 4);
		CHECK(calculateRegionArea(regions[2]) == 4);
		CHECK(calculateRegionArea(regions[3]) == 1);
		CHECK(calculateRegionArea(regions[4]) == 3);
	}

	{
		const vector<string> lines =
		{
			"OOOOO",
			"OXOXO",
			"OOOOO",
			"OXOXO",
			"OOOOO",
		};

		BoundedGrid2D<char> gardenPlotMap(lines);
		vector<vector<Point2uz>> regions;

		findRegions(gardenPlotMap, regions);

		CHECK(regions.size() == 5);

		CHECK(calculateRegionArea(regions[0]) == 21);
		CHECK(calculateRegionArea(regions[1]) == 1);
		CHECK(calculateRegionArea(regions[2]) == 1);
		CHECK(calculateRegionArea(regions[3]) == 1);
		CHECK(calculateRegionArea(regions[4]) == 1);
	}
}

TEST_CASE("calculateRegionPerimeter")
{
	{
		const vector<string> lines =
		{
			"AAAA",
			"BBCD",
			"BBCC",
			"EEEC",
		};

		BoundedGrid2D<char> gardenPlotMap(lines);
		vector<vector<Point2uz>> regions;

		findRegions(gardenPlotMap, regions);

		CHECK(regions.size() == 5);

		CHECK(calculateRegionPerimeter(regions[0], gardenPlotMap) == 10);
		CHECK(calculateRegionPerimeter(regions[1], gardenPlotMap) == 8);
		CHECK(calculateRegionPerimeter(regions[2], gardenPlotMap) == 10);
		CHECK(calculateRegionPerimeter(regions[3], gardenPlotMap) == 4);
		CHECK(calculateRegionPerimeter(regions[4], gardenPlotMap) == 8);
	}

	{
		const vector<string> lines =
		{
			"OOOOO",
			"OXOXO",
			"OOOOO",
			"OXOXO",
			"OOOOO",
		};

		BoundedGrid2D<char> gardenPlotMap(lines);
		vector<vector<Point2uz>> regions;

		findRegions(gardenPlotMap, regions);

		CHECK(regions.size() == 5);

		CHECK(calculateRegionPerimeter(regions[0], gardenPlotMap) == 36);
		CHECK(calculateRegionPerimeter(regions[1], gardenPlotMap) == 4);
		CHECK(calculateRegionPerimeter(regions[2], gardenPlotMap) == 4);
		CHECK(calculateRegionPerimeter(regions[3], gardenPlotMap) == 4);
		CHECK(calculateRegionPerimeter(regions[4], gardenPlotMap) == 4);
	}
}

TEST_CASE("calculateRegionFencePrice")
{
	{
		const vector<string> lines =
		{
			"AAAA",
			"BBCD",
			"BBCC",
			"EEEC",
		};

		BoundedGrid2D<char> gardenPlotMap(lines);
		vector<vector<Point2uz>> regions;

		findRegions(gardenPlotMap, regions);

		CHECK(regions.size() == 5);

		CHECK(calculateRegionFencePrice(regions[0], gardenPlotMap) == 40);
		CHECK(calculateRegionFencePrice(regions[1], gardenPlotMap) == 32);
		CHECK(calculateRegionFencePrice(regions[2], gardenPlotMap) == 40);
		CHECK(calculateRegionFencePrice(regions[3], gardenPlotMap) == 4);
		CHECK(calculateRegionFencePrice(regions[4], gardenPlotMap) == 24);
	}

	{
		const vector<string> lines =
		{
			"OOOOO",
			"OXOXO",
			"OOOOO",
			"OXOXO",
			"OOOOO",
		};

		BoundedGrid2D<char> gardenPlotMap(lines);
		vector<vector<Point2uz>> regions;

		findRegions(gardenPlotMap, regions);

		CHECK(regions.size() == 5);

		CHECK(calculateRegionFencePrice(regions[0], gardenPlotMap) == 756);
		CHECK(calculateRegionFencePrice(regions[1], gardenPlotMap) == 4);
		CHECK(calculateRegionFencePrice(regions[2], gardenPlotMap) == 4);
		CHECK(calculateRegionFencePrice(regions[3], gardenPlotMap) == 4);
		CHECK(calculateRegionFencePrice(regions[4], gardenPlotMap) == 4);
	}
}

TEST_CASE("calculateGardenFencePrice")
{
	{
		const vector<string> lines =
		{
			"AAAA",
			"BBCD",
			"BBCC",
			"EEEC",
		};

		BoundedGrid2D<char> gardenPlotMap(lines);

		CHECK(calculateGardenFencePrice(gardenPlotMap) == 140);
	}

	{
		const vector<string> lines =
		{
			"OOOOO",
			"OXOXO",
			"OOOOO",
			"OXOXO",
			"OOOOO",
		};

		BoundedGrid2D<char> gardenPlotMap(lines);

		CHECK(calculateGardenFencePrice(gardenPlotMap) == 772);
	}

	{
		const vector<string> lines =
		{
			"RRRRIICCFF",
			"RRRRIICCCF",
			"VVRRRCCFFF",
			"VVRCCCJFFF",
			"VVVVCJJCFE",
			"VVIVCCJJEE",
			"VVIIICJJEE",
			"MIIIIIJJEE",
			"MIIISIJEEE",
			"MMMISSJEEE",
		};

		BoundedGrid2D<char> gardenPlotMap(lines);

		CHECK(calculateGardenFencePrice(gardenPlotMap) == 1930);
	}
}

TEST_CASE("findRegionBoundingBox")
{
	{
		const vector<string> lines =
		{
			"AAAA",
			"BBCD",
			"BBCC",
			"EEEC",
		};

		BoundedGrid2D<char> gardenPlotMap(lines);
		vector<vector<Point2uz>> regions;

		findRegions(gardenPlotMap, regions);

		CHECK(regions.size() == 5);

		Point2uz topLeftPos;
		Point2uz bottomRightPos;

		findRegionBoundingBox(regions[0], topLeftPos, bottomRightPos);
		CHECK(topLeftPos == Point2uz(0, 0));
		CHECK(bottomRightPos == Point2uz(3, 0));

		findRegionBoundingBox(regions[1], topLeftPos, bottomRightPos);
		CHECK(topLeftPos == Point2uz(0, 1));
		CHECK(bottomRightPos == Point2uz(1, 2));

		findRegionBoundingBox(regions[2], topLeftPos, bottomRightPos);
		CHECK(topLeftPos == Point2uz(2, 1));
		CHECK(bottomRightPos == Point2uz(3, 3));

		findRegionBoundingBox(regions[3], topLeftPos, bottomRightPos);
		CHECK(topLeftPos == Point2uz(3, 1));
		CHECK(bottomRightPos == Point2uz(3, 1));

		findRegionBoundingBox(regions[4], topLeftPos, bottomRightPos);
		CHECK(topLeftPos == Point2uz(0, 3));
		CHECK(bottomRightPos == Point2uz(2, 3));
	}

	{
		const vector<string> lines =
		{
			"OOOOO",
			"OXOXO",
			"OOOOO",
			"OXOXO",
			"OOOOO",
		};

		BoundedGrid2D<char> gardenPlotMap(lines);
		vector<vector<Point2uz>> regions;

		findRegions(gardenPlotMap, regions);

		CHECK(regions.size() == 5);

		Point2uz topLeftPos;
		Point2uz bottomRightPos;

		findRegionBoundingBox(regions[0], topLeftPos, bottomRightPos);
		CHECK(topLeftPos == Point2uz(0, 0));
		CHECK(bottomRightPos == Point2uz(4, 4));

		findRegionBoundingBox(regions[1], topLeftPos, bottomRightPos);
		CHECK(topLeftPos == Point2uz(1, 1));
		CHECK(bottomRightPos == Point2uz(1, 1));

		findRegionBoundingBox(regions[2], topLeftPos, bottomRightPos);
		CHECK(topLeftPos == Point2uz(3, 1));
		CHECK(bottomRightPos == Point2uz(3, 1));

		findRegionBoundingBox(regions[3], topLeftPos, bottomRightPos);
		CHECK(topLeftPos == Point2uz(1, 3));
		CHECK(bottomRightPos == Point2uz(1, 3));

		findRegionBoundingBox(regions[4], topLeftPos, bottomRightPos);
		CHECK(topLeftPos == Point2uz(3, 3));
		CHECK(bottomRightPos == Point2uz(3, 3));
	}
}

#else // #ifdef AOC_TEST_SOLUTION

class GardenGroups : public PuzzleSolution<size_t>
{
private:
	void processInput(const string& puzzleInputFilePath) override;
	size_t answer1() override;
	size_t answer2() override;

private:
	BoundedGrid2D<char> gardenPlotMap_;
};

void GardenGroups::processInput(const string& puzzleInputFilePath)
{
	PuzzleSolution::processInput(puzzleInputFilePath);

	AOC_ENFORCE(!input().empty());
	AOC_ENFORCE(!(input()[0].empty()));

	gardenPlotMap_.reset(input());
}

size_t GardenGroups::answer1()
{
	return calculateGardenFencePrice(gardenPlotMap_);
}

size_t GardenGroups::answer2()
{
	return 0;
}

int main(int argc, char* argv[])
{
	return GardenGroups().run((argc > 1) ? argv[1] : "202412.txt");
}

#endif // #ifdef AOC_TEST_SOLUTION

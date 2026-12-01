#include "aoc.h"

#ifdef AOC_TEST_SOLUTION
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"
#endif

using namespace fmt;
using namespace aoc;
using namespace std;

bool isAccessibleRoll(const BoundedGrid2D<char> diagram,
                      size_t x, size_t y)
{
	AOC_ASSERT(diagram.cell(x, y) == '@');

	const auto neighbors = diagram.constNeighbors(x, y);

	size_t rollNeighborCellCounter = 0;

	for(size_t i=0; i<neighbors.count(); ++i)
		if(diagram.cell(neighbors.position(i)) == '@')
			++rollNeighborCellCounter;

	return rollNeighborCellCounter < 4;
}

size_t countAccessibleRolls(const BoundedGrid2D<char> diagram)
{
	size_t accessibleRollsCounter = 0;

	for(size_t x=0; x<diagram.width(); ++x)
		for(size_t y=0; y<diagram.height(); ++y)
			if(diagram.cell(x, y) == '@')
				if(isAccessibleRoll(diagram, x, y))
					++accessibleRollsCounter;

	return accessibleRollsCounter;
}

size_t removeAccessibleRolls(BoundedGrid2D<char>& diagram)
{
	BoundedGrid2D<char> tempDiagram(diagram);

	size_t accessibleRollsCounter = 0;

	for(size_t x=0; x<diagram.width(); ++x)
	{
		for(size_t y=0; y<diagram.height(); ++y)
		{
			if(diagram.cell(x, y) == '@')
			{
				if(isAccessibleRoll(diagram, x, y))
				{
					tempDiagram.setCell(x, y, 'x');

					++accessibleRollsCounter;
				}
			}
		}
	}

	if(accessibleRollsCounter > 0)
		for(size_t x=0; x<tempDiagram.width(); ++x)
			for(size_t y=0; y<tempDiagram.height(); ++y)
				if(tempDiagram.cell(x, y) == 'x')
					diagram.setCell(x, y, '.');

	return accessibleRollsCounter;
}

size_t removeAllAccessibleRolls(BoundedGrid2D<char>& diagram)
{
	size_t numRemovedRolls = 0;
	size_t totalRemovedRolls = 0;

	while((numRemovedRolls = removeAccessibleRolls(diagram)) > 0)
		totalRemovedRolls += numRemovedRolls;

	return totalRemovedRolls;
}

#ifdef AOC_TEST_SOLUTION

TEST_CASE("isAccessibleRoll")
{
	const vector<string> lines =
	{
		"..@@.@@@@.",
		"@@@.@.@.@@",
		"@@@@@.@.@@",
		"@.@@@@..@.",
		"@@.@@@@.@@",
		".@@@@@@@.@",
		".@.@.@.@@@",
		"@.@@@.@@@@",
		".@@@@@@@@.",
		"@.@.@@@.@.",
	};

	BoundedGrid2D<char> diagram(lines);

	const vector<string> lines2 =
	{
		"..xx.xx@x.",
		"x@@.@.@.@@",
		"@@@@@.x.@@",
		"@.@@@@..@.",
		"x@.@@@@.@x",
		".@@@@@@@.@",
		".@.@.@.@@@",
		"x.@@@.@@@@",
		".@@@@@@@@.",
		"x.x.@@@.x.",
	};

	BoundedGrid2D<char> markedDiagram(lines2);

	for(size_t x=0; x<markedDiagram.width(); ++x)
		for(size_t y=0; y<markedDiagram.height(); ++y)
			if(markedDiagram.cell(x, y) == 'x')
				CHECK(isAccessibleRoll(diagram, x, y));
}

TEST_CASE("countAccessibleRolls")
{
	const vector<string> lines =
	{
		"..@@.@@@@.",
		"@@@.@.@.@@",
		"@@@@@.@.@@",
		"@.@@@@..@.",
		"@@.@@@@.@@",
		".@@@@@@@.@",
		".@.@.@.@@@",
		"@.@@@.@@@@",
		".@@@@@@@@.",
		"@.@.@@@.@.",
	};

	BoundedGrid2D<char> diagram(lines);

	CHECK(countAccessibleRolls(diagram) == 13);
}

TEST_CASE("removeAccessibleRolls")
{
	const vector<string> lines =
	{
		"..@@.@@@@.",
		"@@@.@.@.@@",
		"@@@@@.@.@@",
		"@.@@@@..@.",
		"@@.@@@@.@@",
		".@@@@@@@.@",
		".@.@.@.@@@",
		"@.@@@.@@@@",
		".@@@@@@@@.",
		"@.@.@@@.@.",
	};

	BoundedGrid2D<char> diagram(lines);

	CHECK(removeAccessibleRolls(diagram) == 13);

	const vector<string> lines2 =
	{
		".......@..",
		".@@.@.@.@@",
		"@@@@@...@@",
		"@.@@@@..@.",
		".@.@@@@.@.",
		".@@@@@@@.@",
		".@.@.@.@@@",
		"..@@@.@@@@",
		".@@@@@@@@.",
		"....@@@...",
	};

	BoundedGrid2D<char> expectedDiagram(lines2);

	CHECK(diagram.toString() == expectedDiagram.toString());
}

TEST_CASE("removeAllAccessibleRolls")
{
	const vector<string> lines =
	{
		"..@@.@@@@.",
		"@@@.@.@.@@",
		"@@@@@.@.@@",
		"@.@@@@..@.",
		"@@.@@@@.@@",
		".@@@@@@@.@",
		".@.@.@.@@@",
		"@.@@@.@@@@",
		".@@@@@@@@.",
		"@.@.@@@.@.",
	};

	BoundedGrid2D<char> diagram(lines);

	CHECK(removeAllAccessibleRolls(diagram) == 43);
}

#else // #ifdef AOC_TEST_SOLUTION

class PrintingDepartment : public PuzzleSolution<int>
{
private:
	void processInput(const string& puzzleInputFilePath) override;
	int answer1() override;
	int answer2() override;

private:
	BoundedGrid2D<char> diagram_;
};

void PrintingDepartment::processInput(const string& puzzleInputFilePath)
{
	PuzzleSolution::processInput(puzzleInputFilePath);

	AOC_ENFORCE(!input().empty());
	AOC_ENFORCE(!(input()[0].empty()));

	diagram_.reset(input());
}

int PrintingDepartment::answer1()
{
	return countAccessibleRolls(diagram_);
}

int PrintingDepartment::answer2()
{
	return removeAllAccessibleRolls(diagram_);
}

int main(int argc, char* argv[])
{
	return PrintingDepartment().run((argc > 1) ? argv[1] : "202504.txt");
}

#endif // #ifdef AOC_TEST_SOLUTION

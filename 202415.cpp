#include "aoc.h"

#ifdef AOC_TEST_SOLUTION
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"
#endif

using namespace fmt;
using namespace aoc;
using namespace std;

int findAnswer1()
{
	return 1;
}

int findAnswer2()
{
	return 2;
}

#ifdef AOC_TEST_SOLUTION

TEST_CASE("findAnswer1")
{
	CHECK(findAnswer1() == 1);
}

TEST_CASE("findAnswer2")
{
	CHECK(findAnswer2() == 2);
}

#else // #ifdef AOC_TEST_SOLUTION

class WarehouseWoes : public PuzzleSolution<int>
{
private:
	void processInput(const string& puzzleInputFilePath) override;
	int answer1() override;
	int answer2() override;

private:
	BoundedGrid2D<char> warehouseMap_;
	size_t robotMovementsFirstLineIndex_;
};

void WarehouseWoes::processInput(const string& puzzleInputFilePath)
{
	PuzzleSolution::processInput(puzzleInputFilePath);

	AOC_ENFORCE(!input().empty());
	AOC_ENFORCE(input().size() >= 3);

	auto found = find(input().begin(),
	                  input().end(),
	                  "");

	AOC_ENFORCE(found != input().end());

	const size_t emptyLineIndex = distance(input().begin(), found);
	const size_t warehouseMapHeight = emptyLineIndex;

	warehouseMap_.reset(input(), warehouseMapHeight);

	robotMovementsFirstLineIndex_ = emptyLineIndex + 1;

	AOC_ENFORCE(robotMovementsFirstLineIndex_ < input().size());
}

int WarehouseWoes::answer1()
{
	return 0;
}

int WarehouseWoes::answer2()
{
	return 0;
}

int main(int argc, char* argv[])
{
	return WarehouseWoes().run((argc > 1) ? argv[1] : "202415.txt");
}

#endif // #ifdef AOC_TEST_SOLUTION

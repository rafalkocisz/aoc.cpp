#include "aoc.h"

#ifdef AOC_TEST_SOLUTION
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"
#endif

using namespace fmt;
using namespace aoc;
using namespace std;

int findMostCommonID(const map<int, int>& ids)
{
	AOC_ASSERT(ids.size() > 0);

	int maxCounter = -1;
	int mostCommonId = -1;

	for(const auto&[id, counter] : ids)
	{
		if(counter > maxCounter)
		{
			maxCounter = counter;
			mostCommonId = id;
		}
	}

	AOC_ASSERT(maxCounter > 0);
	AOC_ASSERT(mostCommonId > 0);

	return mostCommonId;
}

tuple<int, int, int> findThreeMostCommonIDs(map<int, int>& ids)
{
	AOC_ASSERT(ids.size() >= 3);

	const int a = findMostCommonID(ids);

	ids.erase(a);

	const int b = findMostCommonID(ids);

	ids.erase(b);

	const int c = findMostCommonID(ids);

	ids.erase(c);

	return make_tuple(a, b, c);
}

tuple<int, int, int> findThreeMostCommonIDs(const vector<string>& ids)
{
	map<int, int> ids2;

	for(const auto& id : ids)
		ids2[stoi(id)]++;

	return findThreeMostCommonIDs(ids2);
}

int findLeastCommonID(const map<int, int>& ids)
{
	AOC_ASSERT(ids.size() > 0);

	int minCounter = std::numeric_limits<int>::max();
	int leastCommonId = std::numeric_limits<int>::max();

	for(const auto&[id, counter] : ids)
	{
		if(counter < minCounter)
		{
			minCounter = counter;
			leastCommonId = id;
		}
	}

	AOC_ASSERT(minCounter > 0);
	AOC_ASSERT(leastCommonId > 0);

	return leastCommonId;
}

tuple<int, int, int> findThreeLeastCommonIDs(map<int, int>& ids)
{
	AOC_ASSERT(ids.size() >= 3);

	const int a = findLeastCommonID(ids);

	ids.erase(a);

	const int b = findLeastCommonID(ids);

	ids.erase(b);

	const int c = findLeastCommonID(ids);

	ids.erase(c);

	return make_tuple(a, b, c);
}

tuple<int, int, int> findThreeLeastCommonIDs(const vector<string>& ids)
{
	map<int, int> ids2;

	for(const auto& id : ids)
		ids2[stoi(id)]++;

	return findThreeLeastCommonIDs(ids2);
}

#ifdef AOC_TEST_SOLUTION

TEST_CASE("findMostCommonID")
{
	const map<int, int> ids =
	{
		{ 3, 3 },
		{ 9, 1 },
		{ 5, 2 },
		{ 1, 2 },
		{ 7, 1 },
	};

	CHECK(findMostCommonID(ids) == 3);
}

TEST_CASE("findThreeMostCommonIDs(map<int, int>& ids)")
{
	map<int, int> ids =
	{
		{ 3, 5 },
		{ 9, 4 },
		{ 5, 2 },
		{ 1, 8 },
		{ 7, 9 },
	};

	CHECK(findThreeMostCommonIDs(ids) == make_tuple(7, 1, 3));
}

TEST_CASE("findThreeMostCommonIDs(const vector<string>& ids)")
{
	const vector<string> ids =
	{
		"1",
		"2",
		"3",
		"1",
		"2",
		"1",
	};

	CHECK(findThreeMostCommonIDs(ids) == make_tuple(1, 2, 3));

	const vector<string> ids2 =
	{
		"1",
		"1",
		"1",
		"2",
		"2",
		"3",
	};

	CHECK(findThreeMostCommonIDs(ids2) == make_tuple(1, 2, 3));

	const vector<string> ids3 =
	{
		"57",
		"57",
		"55",
		"57",
		"76",
		"78",
		"57",
		"45",
		"43",
		"78",
		"43",
		"76",
		"43",
		"78",
		"57",
		"45",
		"57",
		"76",
		"43",
		"43",
		"76",
	};

	CHECK(findThreeMostCommonIDs(ids3) == make_tuple(57, 43, 76));
}

TEST_CASE("findLeastCommonID")
{
	const map<int, int> ids =
	{
		{ 3, 3 },
		{ 9, 1 },
		{ 5, 2 },
		{ 1, 2 },
		{ 7, 7 },
	};

	CHECK(findLeastCommonID(ids) == 9);
}

TEST_CASE("findThreeLeastCommonIDs(map<int, int>& ids)")
{
	map<int, int> ids =
	{
		{ 3, 5 },
		{ 9, 4 },
		{ 5, 2 },
		{ 1, 8 },
		{ 7, 9 },
	};

	CHECK(findThreeLeastCommonIDs(ids) == make_tuple(5, 9, 3));
}

TEST_CASE("findThreeLeastCommonIDs(const vector<string>& ids)")
{
	const vector<string> ids =
	{
		"1",
		"2",
		"3",
		"1",
		"2",
		"1",
	};

	CHECK(findThreeLeastCommonIDs(ids) == make_tuple(3, 2, 1));

	const vector<string> ids2 =
	{
		"1",
		"1",
		"1",
		"2",
		"2",
		"3",
	};

	CHECK(findThreeLeastCommonIDs(ids2) == make_tuple(3, 2, 1));

	const vector<string> ids3 =
	{
		"57",
		"57",
		"55",
		"57",
		"76",
		"78",
		"57",
		"45",
		"43",
		"78",
		"43",
		"76",
		"43",
		"78",
		"57",
		"45",
		"57",
		"76",
		"43",
		"43",
		"76",
	};

	CHECK(findThreeLeastCommonIDs(ids3) == make_tuple(55, 45, 78));
}

#else // #ifdef AOC_TEST_SOLUTION

class DustyShed : public PuzzleSolution<int>
{
private:
	int answer1() override;
	int answer2() override;
};

int DustyShed::answer1()
{
	const auto [a, b, c] = findThreeMostCommonIDs(input());

	return a * b * c;
}

int DustyShed::answer2()
{
	const auto [a, b, c] = findThreeLeastCommonIDs(input());

	return a * b * c;
}

int main(int argc, char* argv[])
{
	return DustyShed().run((argc > 1) ? argv[1] : "202601.txt");
}

#endif // #ifdef AOC_TEST_SOLUTION

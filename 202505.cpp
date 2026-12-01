#include "aoc.h"

#ifdef AOC_TEST_SOLUTION
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"
#endif

using namespace fmt;
using namespace aoc;
using namespace std;

class Range
{
	friend bool operator==(const Range&,
	                       const Range&) = default;

public:
	Range(long long minId, long long maxId)
		: minId_(minId)
		, maxId_(maxId)
	{
		AOC_ASSERT(minId <= maxId);
	}

public:
	bool includes(const Range& other) const
	{
		return MathUtils::isInRange(other.minId_, minId_, maxId_) &&
		       MathUtils::isInRange(other.maxId_, minId_, maxId_);
	}

	bool overlaps(const Range& other)
	{
		return MathUtils::isInRange(other.minId_, minId_, maxId_) ||
		       MathUtils::isInRange(other.maxId_, minId_, maxId_);
	}

	long long size() const
	{
		AOC_ASSERT(minId_ <= maxId_);

		return (maxId_ - minId_) + 1ll;
	}

public:
	bool merge(const Range& other)
	{
		if(overlaps(other))
		{
			if(other.minId_ < minId_)
				minId_ = other.minId_;

			if(other.maxId_ > maxId_)
				maxId_ = other.maxId_;

			return true;
		}

		return false;
	}

public:
	string toString() const
	{
		return format("{}-{}",
		              to_string(minId_),
		              to_string(maxId_));
	}

public:
	long long minId_;
	long long maxId_;
};

Range parseRange(const string& rangeStr)
{
	static const regex rangeRegex(R"((\d+)-(\d+))");

	smatch rangeMatch;

	if(regex_match(rangeStr,
	               rangeMatch,
	               rangeRegex))
	{
		constexpr size_t expectedRangeMatchSize = 3;

		AOC_ENFORCE(rangeMatch.size() == expectedRangeMatchSize);

		long long minId = 0;
		long long maxId = 0;

		try
		{
			minId = stoll(rangeMatch[1].str());
			maxId = stoll(rangeMatch[2].str());
		}
		catch(const invalid_argument& e)
		{
			panic(e.what());
		}

		AOC_ENFORCE(minId <= maxId);

		return Range(minId, maxId);
	}
	else
		panic(format("invalid range string: '{}'", rangeStr));

	return Range(0, 0);
}

long long parseId(const string& idStr)
{
	try
	{
		return stoll(idStr);
	}
	catch(const invalid_argument& e)
	{
		panic(e.what());
	}

	return 0;
}

void parseInput(const vector<string>& lines,
                vector<Range>& ranges,
                vector<long long>& ids)
{
	bool parseRanges = true;

	for(const auto& line : lines)
	{
		if(line.empty())
		{
			parseRanges = false;

			continue;
		}

		if(parseRanges)
		{
			ranges.push_back(parseRange(line));
		}
		else
		{
			ids.push_back(parseId(line));
		}
	}
}

size_t countFreshIngredientIds(const vector<Range>& ranges,
                               const vector<long long>& ids)
{
	set<long long> freshIngredientIds;

	for(auto id : ids)
		for(const auto& range : ranges)
			if(MathUtils::isInRange(id, range.minId_, range.maxId_))
				freshIngredientIds.insert(id);

	return freshIngredientIds.size();
}

long long countFreshIngredientIds2(vector<Range>& ranges)
{
	vector<bool> skipRange(ranges.size(), false);

	for(size_t i=0; i<ranges.size(); ++i)
	{
		for(size_t j=0; j<ranges.size(); ++j)
		{
			if((i == j) || skipRange[j])
				continue;

			if(ranges[j].includes(ranges[i]))
			{
				skipRange[i] = true;

				break;
			}

			if(ranges[j].overlaps(ranges[i]))
			{
				ranges[j].merge(ranges[i]);

				skipRange[i] = true;

				break;
			}
		}
	}

	long long freshIngredientCounter = 0;

	for(size_t i=0; i<ranges.size(); ++i)
	{
		if(skipRange[i])
			continue;

		freshIngredientCounter += ranges[i].size();
	}

	return freshIngredientCounter;
}

#ifdef AOC_TEST_SOLUTION

TEST_CASE("Range")
{
	SUBCASE("Range")
	{
		Range r1(11, 22);
		CHECK(r1.minId_ == 11);
		CHECK(r1.maxId_ == 22);

		Range r2(1188511880, 1188511890);
		CHECK(r2.minId_ == 1188511880);
		CHECK(r2.maxId_ == 1188511890);
	}

	SUBCASE("includes")
	{
		Range r1(3, 5);
		Range r2(3, 4);
		Range r3(4, 4);
		Range r4(4, 5);
		Range r5(3, 5);
		Range r6(2, 5);
		Range r7(4, 6);
		Range r8(0, 2);
		Range r9(7, 9);

		CHECK(r1.includes(r2));
		CHECK(r1.includes(r3));
		CHECK(r1.includes(r4));
		CHECK(r1.includes(r5));
		CHECK(!r1.includes(r6));
		CHECK(!r1.includes(r7));
		CHECK(!r1.includes(r8));
		CHECK(!r1.includes(r9));
	}

	SUBCASE("overlaps")
	{
		Range r1(3, 5);
		Range r2(3, 4);
		Range r3(4, 4);
		Range r4(4, 5);
		Range r5(3, 5);
		Range r6(2, 5);
		Range r7(4, 6);
		Range r8(0, 2);
		Range r9(7, 9);

		CHECK(r1.overlaps(r2));
		CHECK(r1.overlaps(r3));
		CHECK(r1.overlaps(r4));
		CHECK(r1.overlaps(r5));
		CHECK(r1.overlaps(r6));
		CHECK(r1.overlaps(r7));
		CHECK(!r1.overlaps(r8));
		CHECK(!r1.overlaps(r9));
	}

	SUBCASE("merge")
	{
		Range r1(3, 5);
		Range r2(3, 4);
		Range r3(4, 4);
		Range r4(4, 5);
		Range r5(3, 5);
		Range r6(2, 5);
		Range r7(4, 6);
		Range r8(0, 2);
		Range r9(7, 9);

		CHECK(r1.merge(r2));
		CHECK(r1 == Range(3, 5));

		CHECK(r1.merge(r3));
		CHECK(r1 == Range(3, 5));

		CHECK(r1.merge(r4));
		CHECK(r1 == Range(3, 5));

		CHECK(r1.merge(r5));
		CHECK(r1 == Range(3, 5));

		CHECK(r1.merge(r6));
		CHECK(r1 == Range(2, 5));

		CHECK(r1.merge(r7));
		CHECK(r1 == Range(2, 6));

		CHECK(r1.merge(r8));
		CHECK(r1 == Range(0, 6));

		CHECK(!r1.merge(r9));
		CHECK(r1 == Range(0, 6));
	}
}

TEST_CASE("parseRange")
{
	CHECK(parseRange("3-5") == Range(3, 5));
	CHECK(parseRange("10-14") == Range(10, 14));
	CHECK(parseRange("16-20") == Range(16, 20));
	CHECK(parseRange("12-18") == Range(12, 18));
	CHECK_THROWS_WITH_AS(parseRange("12a-34b"), "invalid range string: '12a-34b'", runtime_error);
	CHECK_THROWS_WITH_AS(parseRange("-10-20"), "invalid range string: '-10-20'", runtime_error);
	CHECK_THROWS_WITH_AS(parseRange("10-"), "invalid range string: '10-'", runtime_error);
	CHECK_THROWS_WITH_AS(parseRange("20-10"), "enforcement failed with condition 'minId <= maxId'", runtime_error);
}

TEST_CASE("parseId")
{
	CHECK(parseId("1") == 1);
	CHECK(parseId("5") == 5);
	CHECK(parseId("8") == 8);
	CHECK(parseId("11") == 11);
	CHECK(parseId("17") == 17);
	CHECK(parseId("32") == 32);
}

TEST_CASE("parseInput")
{
	const vector<string> lines =
	{
		"3-5",
		"10-14",
		"16-20",
		"12-18",
		"",
		"1",
		"5",
		"8",
		"11",
		"17",
		"32",
	};

	vector<Range> ranges;
	vector<long long> ids;

	parseInput(lines, ranges, ids);

	CHECK(ranges.size() == 4);
	CHECK(ranges[0] == Range(3, 5));
	CHECK(ranges[1] == Range(10, 14));
	CHECK(ranges[2] == Range(16, 20));
	CHECK(ranges[3] == Range(12, 18));

	CHECK(ids.size() == 6);
	CHECK(ids[0] == 1);
	CHECK(ids[1] == 5);
	CHECK(ids[2] == 8);
	CHECK(ids[3] == 11);
	CHECK(ids[4] == 17);
	CHECK(ids[5] == 32);
}

TEST_CASE("countFreshIngredientIds")
{
	const vector<string> lines =
	{
		"3-5",
		"10-14",
		"16-20",
		"12-18",
		"",
		"1",
		"5",
		"8",
		"11",
		"17",
		"32",
	};

	vector<Range> ranges;
	vector<long long> ids;

	parseInput(lines, ranges, ids);

	CHECK(countFreshIngredientIds(ranges, ids) == 3);
}

TEST_CASE("countFreshIngredientIds2")
{
	const vector<string> lines =
	{
		"3-5",
		"10-14",
		"16-20",
		"12-18",
		"",
		"1",
		"5",
		"8",
		"11",
		"17",
		"32",
	};

	vector<Range> ranges;
	vector<long long> ids;

	parseInput(lines, ranges, ids);

	CHECK(countFreshIngredientIds2(ranges) == 14);
}

#else // #ifdef AOC_TEST_SOLUTION

class Cafeteria : public PuzzleSolution<long long>
{
private:
	void processInput(const string& puzzleInputFilePath) override;
	long long answer1() override;
	long long answer2() override;

private:
	vector<Range> ranges_;
	vector<long long> ids_;
};

void Cafeteria::processInput(const string& puzzleInputFilePath)
{
	PuzzleSolution::processInput(puzzleInputFilePath);

	parseInput(input(), ranges_, ids_);
}

long long Cafeteria::answer1()
{
	return countFreshIngredientIds(ranges_, ids_);
}

long long Cafeteria::answer2()
{
	return countFreshIngredientIds2(ranges_);
}

int main(int argc, char* argv[])
{
	return Cafeteria().run((argc > 1) ? argv[1] : "202505.txt");
}

#endif // #ifdef AOC_TEST_SOLUTION

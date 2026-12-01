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

vector<Range> parseRanges(const vector<string>& lines)
{
	vector<Range> ranges;

	for(const auto& line : lines)
		ranges.push_back(parseRange(line));

	return ranges;
}

vector<string> extractRangeStrs(const string& input)
{
	return StringUtils::tokenize(input);
}

bool isInvalidId(const string& id)
{
	AOC_ASSERT(id.size() > 0);

	if(!isEven(id.size()))
		return false;

	const size_t idHalfSize = id.size() / 2;

	return id.substr(0, idHalfSize) == id.substr(idHalfSize, idHalfSize);
}

bool isInvalidId2(const string& id)
{
	AOC_ASSERT(id.size() > 0);

	if(id.size() == 1)
		return false;

	if(id.find_first_not_of(id[0]) == string::npos)
		return true;

	const size_t idHalfSize = id.size() / 2;

	for(size_t idSubstrSize=2; idSubstrSize<=idHalfSize; ++idSubstrSize)
	{
		bool skip = false;

		if((id.size() % idSubstrSize) == 0)
		{
			const auto idSubstr = id.substr(0, idSubstrSize);
			const auto numRemainingIdSubstrs = (id.size() / idSubstrSize) - 1;

			for(size_t i=0; i<numRemainingIdSubstrs; ++i)
			{
				if(idSubstr != id.substr((i + 1) * idSubstrSize, idSubstrSize))
				{
					skip = true;

					break;
				}
			}

			if(!skip)
				return true;
		}
	}

	return false;
}

size_t countInvalidIds(const Range& range)
{
	size_t numInvalidIds = 0;

	for(long long id=range.minId_; id<=range.maxId_; ++id)
		if(isInvalidId(to_string(id)))
			++numInvalidIds;

	return numInvalidIds;
}

long long sumInvalidIds(const vector<Range>& ranges)
{
	long long sum = 0;

	for(const auto& range : ranges)
		for(long long id=range.minId_; id<=range.maxId_; ++id)
			if(isInvalidId(to_string(id)))
				sum += id;

	return sum;
}

long long sumInvalidIds2(const vector<Range>& ranges)
{
	long long sum = 0;

	for(const auto& range : ranges)
		for(long long id=range.minId_; id<=range.maxId_; ++id)
			if(isInvalidId2(to_string(id)))
				sum += id;

	return sum;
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
}

TEST_CASE("parseRange")
{
	CHECK(parseRange("1-1") == Range(1, 1));
	CHECK(parseRange("11-22") == Range(11, 22));
	CHECK(parseRange("95-115") == Range(95, 115));
	CHECK(parseRange("998-1012") == Range(998, 1012));
	CHECK(parseRange("1188511880-1188511890") == Range(1188511880, 1188511890));
	CHECK(parseRange("222220-222224") == Range(222220, 222224));
	CHECK(parseRange("1698522-1698528") == Range(1698522, 1698528));
	CHECK(parseRange("446443-446449") == Range(446443, 446449));
	CHECK(parseRange("38593856-38593862") == Range(38593856, 38593862));
	CHECK_THROWS_WITH_AS(parseRange("12a-34b"), "invalid range string: '12a-34b'", runtime_error);
	CHECK_THROWS_WITH_AS(parseRange("-10-20"), "invalid range string: '-10-20'", runtime_error);
	CHECK_THROWS_WITH_AS(parseRange("10-"), "invalid range string: '10-'", runtime_error);
	CHECK_THROWS_WITH_AS(parseRange("20-10"), "enforcement failed with condition 'minId <= maxId'", runtime_error);
	CHECK(parseRange("16100064-16192119") == Range(16100064, 16192119));
	CHECK(parseRange("2117697596-2117933551") == Range(2117697596, 2117933551));
	CHECK(parseRange("9999936269-10000072423") == Range(9999936269, 10000072423));
}

TEST_CASE("parseRanges")
{
	const vector<string> lines =
	{
		"11-22",
		"95-115",
		"998-1012",
		"1188511880-1188511890",
		"222220-222224",
		"1698522-1698528",
		"446443-446449",
		"38593856-38593862",
	};

	const auto ranges = parseRanges(lines);

	CHECK(ranges.size() == 8);
	CHECK(ranges[0] == Range(11, 22));
	CHECK(ranges[1] == Range(95, 115));
	CHECK(ranges[2] == Range(998, 1012));
	CHECK(ranges[3] == Range(1188511880, 1188511890));
	CHECK(ranges[4] == Range(222220, 222224));
	CHECK(ranges[5] == Range(1698522, 1698528));
	CHECK(ranges[6] == Range(446443, 446449));
	CHECK(ranges[7] == Range(38593856, 38593862));
}

TEST_CASE("extractRangeStrs")
{
	string input("11-22,95-115,998-1012,1188511880-1188511890,222220-222224,1698522-1698528,446443-446449,38593856-38593862,565653-565659,824824821-824824827,2121212118-2121212124");

	const vector<string> rangeStrs =
	{
		"11-22",
		"95-115",
		"998-1012",
		"1188511880-1188511890",
		"222220-222224",
		"1698522-1698528",
		"446443-446449",
		"38593856-38593862",
		"565653-565659",
		"824824821-824824827",
		"2121212118-2121212124",
	};

	CHECK(extractRangeStrs(input) == rangeStrs);
}

TEST_CASE("isInvalidId")
{
	CHECK( isInvalidId("11"));
	CHECK(!isInvalidId("16"));
	CHECK( isInvalidId("22"));
	CHECK(!isInvalidId("95"));
	CHECK( isInvalidId("99"));
	CHECK(!isInvalidId("115"));
	CHECK(!isInvalidId("998"));
	CHECK( isInvalidId("1010"));
	CHECK(!isInvalidId("1012"));
	CHECK(!isInvalidId("1188511880"));
	CHECK( isInvalidId("1188511885"));
	CHECK(!isInvalidId("1188511890"));
	CHECK(!isInvalidId("222220"));
	CHECK( isInvalidId("222222"));
	CHECK(!isInvalidId("222224"));
	CHECK(!isInvalidId("1698522"));
	CHECK(!isInvalidId("1698528"));
	CHECK(!isInvalidId("446443"));
	CHECK( isInvalidId("446446"));
	CHECK(!isInvalidId("446449"));
	CHECK(!isInvalidId("38593856"));
	CHECK( isInvalidId("38593859"));
	CHECK(!isInvalidId("38593862"));
}

TEST_CASE("isInvalidId2")
{
	CHECK( isInvalidId2("11"));
	CHECK(!isInvalidId2("16"));
	CHECK( isInvalidId2("22"));
	CHECK(!isInvalidId2("95"));
	CHECK( isInvalidId2("99"));
	CHECK(!isInvalidId2("115"));
	CHECK(!isInvalidId2("998"));
	CHECK( isInvalidId2("999"));
	CHECK( isInvalidId2("1010"));
	CHECK(!isInvalidId2("1012"));
	CHECK(!isInvalidId2("1188511880"));
	CHECK( isInvalidId2("1188511885"));
	CHECK(!isInvalidId2("1188511890"));
	CHECK(!isInvalidId2("222220"));
	CHECK( isInvalidId2("222222"));
	CHECK(!isInvalidId2("222224"));
	CHECK(!isInvalidId2("1698522"));
	CHECK(!isInvalidId2("1698528"));
	CHECK(!isInvalidId2("446443"));
	CHECK( isInvalidId2("446446"));
	CHECK(!isInvalidId2("446449"));
	CHECK(!isInvalidId2("38593856"));
	CHECK( isInvalidId2("38593859"));
	CHECK(!isInvalidId2("38593862"));
	CHECK( isInvalidId2("565656"));
	CHECK( isInvalidId2("824824824"));
	CHECK( isInvalidId2("2121212121"));
	CHECK(!isInvalidId2("0"));
	CHECK( isInvalidId2("11"));
	CHECK( isInvalidId2("1212"));
	CHECK( isInvalidId2("123123123"));
	CHECK( isInvalidId2("1234123412341234"));
	CHECK( isInvalidId2("12345123451234512345"));
	CHECK( isInvalidId2("1234512345123451234512345"));
	CHECK( isInvalidId2("123456123456123456123456123456123456"));
	CHECK( isInvalidId2("1234567123456712345671234567123456712345671234567"));
	CHECK( isInvalidId2("1234567812345678123456781234567812345678123456781234567812345678"));
	CHECK( isInvalidId2("123456789123456789123456789123456789123456789123456789123456789123456789123456789"));
}

TEST_CASE("countInvalidIds")
{
	CHECK(countInvalidIds(parseRange("11-22")) == 2);
	CHECK(countInvalidIds(parseRange("95-115")) == 1);
	CHECK(countInvalidIds(parseRange("998-1012")) == 1);
	CHECK(countInvalidIds(parseRange("1188511880-1188511890")) == 1);
	CHECK(countInvalidIds(parseRange("222220-222224")) == 1);
	CHECK(countInvalidIds(parseRange("1698522-1698528")) == 0);
	CHECK(countInvalidIds(parseRange("446443-446449")) == 1);
	CHECK(countInvalidIds(parseRange("38593856-38593862")) == 1);
}

TEST_CASE("sumInvalidIds")
{
	const vector<string> lines =
	{
		"11-22",
		"95-115",
		"998-1012",
		"1188511880-1188511890",
		"222220-222224",
		"1698522-1698528",
		"446443-446449",
		"38593856-38593862",
		"565653-565659",
		"824824821-824824827",
		"2121212118-2121212124",
	};

	const auto ranges = parseRanges(lines);

	CHECK(sumInvalidIds(ranges) == 1227775554);
}

TEST_CASE("sumInvalidIds2")
{
	const vector<string> lines =
	{
		"11-22",
		"95-115",
		"998-1012",
		"1188511880-1188511890",
		"222220-222224",
		"1698522-1698528",
		"446443-446449",
		"38593856-38593862",
		"565653-565659",
		"824824821-824824827",
		"2121212118-2121212124",
	};

	const auto ranges = parseRanges(lines);

	CHECK(sumInvalidIds2(ranges) == 4174379265);
}

#else // #ifdef AOC_TEST_SOLUTION

class GiftShop : public PuzzleSolution<long long>
{
private:
	void processInput(const string& puzzleInputFilePath) override;
	long long answer1() override;
	long long answer2() override;

private:
	vector<Range> ranges_;
};

void GiftShop::processInput(const string& puzzleInputFilePath)
{
	PuzzleSolution::processInput(puzzleInputFilePath);

	AOC_ENFORCE(input().size() == 1);

	auto rangeStrs = extractRangeStrs(input()[0]);

	ranges_ = parseRanges(rangeStrs);
}

long long GiftShop::answer1()
{
	return sumInvalidIds(ranges_);
}

long long GiftShop::answer2()
{
	return sumInvalidIds2(ranges_);
}

int main(int argc, char* argv[])
{
	return GiftShop().run((argc > 1) ? argv[1] : "202502.txt");
}

#endif // #ifdef AOC_TEST_SOLUTION

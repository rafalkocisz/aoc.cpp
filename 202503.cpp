#include "aoc.h"

#ifdef AOC_TEST_SOLUTION
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"
#endif

using namespace fmt;
using namespace aoc;
using namespace std;

char findMaxDigit(const string& bank, size_t startOffset, size_t endOffset)
{
	char maxDigit = '1';

	for(size_t i=startOffset; i<bank.size()-endOffset; ++i)
	{
		AOC_ASSERT(bank[i] >= '1' && bank[i] <= '9');

		if(bank[i] > maxDigit)
			maxDigit = bank[i];
	}

	return maxDigit;
}

long long findMaxJoltage(const string& bank, size_t numDigits)
{
	string joltageStr;

	for(size_t i=0, pos=0; i<numDigits; ++i)
	{
		char maxDigit = findMaxDigit(bank, pos, numDigits-(i+1));

		joltageStr += maxDigit;

		pos = bank.find_first_of(maxDigit, pos);

		AOC_ASSERT(pos != string::npos);

		pos += 1;
	}

	AOC_ASSERT(joltageStr.size() == numDigits);

	return stoll(joltageStr);
}

long long findTotalOutputJoltage(const vector<string>& banks,
                                 size_t numDigits)
{
	long long totalOutputJoltage = 0;

	for(const auto& bank : banks)
		totalOutputJoltage += findMaxJoltage(bank, numDigits);

	return totalOutputJoltage;
}

#ifdef AOC_TEST_SOLUTION

TEST_CASE("findMaxDigit")
{
	CHECK(findMaxDigit("987654321111111", 0, 0) == '9');
	CHECK(findMaxDigit("987654321111111", 1, 0) == '8');
	CHECK(findMaxDigit("987654321111111", 2, 0) == '7');
	CHECK(findMaxDigit("811111111111119", 0, 1) == '8');
	CHECK(findMaxDigit("811111111111119", 1, 1) == '1');
	CHECK(findMaxDigit("811111111111119", 2, 1) == '1');
	CHECK(findMaxDigit("234234234234278", 0, 1) == '7');
	CHECK(findMaxDigit("234234234234278", 1, 1) == '7');
	CHECK(findMaxDigit("234234234234278", 2, 1) == '7');
	CHECK(findMaxDigit("234234234234278", 14, 0) == '8');
}

TEST_CASE("findMaxJoltage")
{
	CHECK(findMaxJoltage("987654321111111", 2) == 98);
	CHECK(findMaxJoltage("811111111111119", 2) == 89);
	CHECK(findMaxJoltage("234234234234278", 2) == 78);
	CHECK(findMaxJoltage("818181911112111", 2) == 92);

	CHECK(findMaxJoltage("987654321111111", 12) == 987654321111);
	CHECK(findMaxJoltage("811111111111119", 12) == 811111111119);
	CHECK(findMaxJoltage("234234234234278", 12) == 434234234278);
	CHECK(findMaxJoltage("818181911112111", 12) == 888911112111);
}

TEST_CASE("findTotalOutputJoltage")
{
	const vector<string> banks =
	{
		"987654321111111",
		"811111111111119",
		"234234234234278",
		"818181911112111",
	};

	CHECK(findTotalOutputJoltage(banks, 2) == 357);
	CHECK(findTotalOutputJoltage(banks, 12) == 3121910778619);
}

#else // #ifdef AOC_TEST_SOLUTION

class Lobby : public PuzzleSolution<long long>
{
private:
	long long answer1() override;
	long long answer2() override;
};

long long Lobby::answer1()
{
	return findTotalOutputJoltage(input(), 2);
}

long long Lobby::answer2()
{
	return findTotalOutputJoltage(input(), 12);
}

int main(int argc, char* argv[])
{
	return Lobby().run((argc > 1) ? argv[1] : "202503.txt");
}

#endif // #ifdef AOC_TEST_SOLUTION

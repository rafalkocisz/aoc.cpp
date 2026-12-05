#include "aoc.h"

#ifdef AOC_TEST_SOLUTION
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"
#endif

using namespace fmt;
using namespace aoc;
using namespace std;

constexpr char colors[]
{
	'r', 'o', 'y', 'g', 'b', 'v'
};

constexpr size_t numColors = sizeof(colors) / sizeof(char);

bool matchInstructions(const string& barcode, const string& instructions)
{
	for(size_t i=0; i<barcode.size(); ++i)
		if(barcode[i] == '?')
			continue;
		else if(barcode[i] != instructions[i % instructions.size()])
			return false;

	return true;
}

bool matchPattern(const string& barcode,
                      const string& pattern,
                      string instructions)
{
	AOC_ASSERT(instructions.size() <= pattern.size());

	if(instructions.size() == pattern.size())
		return matchInstructions(barcode, instructions);
	else
		if(pattern[instructions.size()] != '?')
			return matchPattern(barcode, pattern, instructions + pattern[instructions.size()]);
		else
			for(size_t i=0; i<numColors; ++i)
				if(matchPattern(barcode, pattern, instructions + colors[i]))
					return true;

	return false;
}

bool matchPattern(const string& barcode,
                  const string& pattern)
{
	string instructions;

	return matchPattern(barcode, pattern, instructions);
}

size_t findFewestNumberOfInstructions(const string& barcode, const string& instructions)
{
	AOC_ASSERT(barcode.size() >= instructions.size());

	if(barcode.size() == instructions.size())
		return instructions.size();

	if((instructions.size() > 0) && matchInstructions(barcode, instructions))
		return instructions.size();

	AOC_ASSERT(barcode.size() > instructions.size());

	if(barcode[instructions.size()] != '?')
		return findFewestNumberOfInstructions(barcode, instructions + barcode[instructions.size()]);
	else
	{
		size_t min = barcode.size();

		for(size_t i=0; i<numColors; ++i)
		{
			size_t num = findFewestNumberOfInstructions(barcode, instructions + colors[i]);

			if(num == instructions.size() + 1)
				return num;

			if(num < min)
				min = num;
		}

		return min;
	}

	AOC_ASSERT(false);

	return 0;
}

size_t findFewestNumberOfInstructions(const string& barcode)
{
	string instructions;

	return findFewestNumberOfInstructions(barcode, instructions);
}

bool matchPatternPartially(const string& barcode, const string& pattern)
{
	for(size_t i=0; i<barcode.size(); ++i)
		if(barcode[i] == '?' || pattern[i % pattern.size()] == '?')
			continue;
		else if(barcode[i] != pattern[i % pattern.size()])
			return false;

	return true;
}

size_t findFewestNumberOfInstructionsFaster(const string& barcode)
{
	AOC_ASSERT(barcode.size() > 0);

	for(size_t i=1; i<barcode.size(); ++i)
	{
		string pattern(barcode.substr(0, i));

		if(matchPatternPartially(barcode, pattern))
		{
			if(matchPattern(barcode, pattern))
				return pattern.size();
		}
	}

	return barcode.size();
}

bool matchPattern2(const string& barcode, string pattern)
{
	for(size_t i=0; i<barcode.size(); ++i)
	{
		if(barcode[i] == '?')
		{
			continue;
		}
		else if(barcode[i] != '?' && pattern[i % pattern.size()] == '?')
		{
			pattern[i % pattern.size()] = barcode[i];

			continue;
		}
		else if(barcode[i] != pattern[i % pattern.size()])
		{
			return false;
		}
	}

	return true;
}

size_t findFewestNumberOfInstructionsVeryFast(const string& barcode)
{
	AOC_ASSERT(barcode.size() > 0);

	for(size_t i=1; i<barcode.size(); ++i)
	{
		string pattern(barcode.substr(0, i));

		if(matchPattern2(barcode, pattern))
		{
			return pattern.size();
		}
	}

	return barcode.size();
}

#ifdef AOC_TEST_SOLUTION

TEST_CASE("matchInstructions")
{
	CHECK( matchInstructions("a", "a"));
	CHECK( matchInstructions("bb", "b"));
	CHECK( matchInstructions("ccc", "c"));
	CHECK(!matchInstructions("a", "b"));
	CHECK(!matchInstructions("bb", "c"));
	CHECK(!matchInstructions("ccc", "a"));
	CHECK( matchInstructions("a", "ab"));
	CHECK(!matchInstructions("a", "ba"));
	CHECK( matchInstructions("ab", "ab"));
	CHECK(!matchInstructions("ab", "ba"));
	CHECK( matchInstructions("aba", "ab"));
	CHECK(!matchInstructions("abb", "ab"));
	CHECK( matchInstructions("abab", "ab"));
	CHECK(!matchInstructions("abaa", "ab"));
	CHECK( matchInstructions("r", "rgb"));
	CHECK(!matchInstructions("r", "gbr"));
	CHECK( matchInstructions("rg", "rgb"));
	CHECK(!matchInstructions("rg", "gbr"));
	CHECK( matchInstructions("rgb", "rgb"));
	CHECK(!matchInstructions("rgb", "gbr"));
	CHECK( matchInstructions("rgbr", "rgb"));
	CHECK(!matchInstructions("rgbg", "rgb"));
	CHECK( matchInstructions("rgbrgb", "rgb"));
	CHECK(!matchInstructions("rgbrgg", "rgb"));
	CHECK( matchInstructions("rgbrgbrgbr", "rgb"));
	CHECK(!matchInstructions("rgbrgbrgbr", "rbg"));

	CHECK( matchInstructions("?", "a"));
	CHECK( matchInstructions("?b", "b"));
	CHECK( matchInstructions("??", "c"));
	CHECK( matchInstructions("c?c", "c"));
	CHECK( matchInstructions("?c?", "c"));
	CHECK(!matchInstructions("c?c", "a"));
	CHECK( matchInstructions("ab?", "ab"));
	CHECK( matchInstructions("?ba", "ab"));
	CHECK( matchInstructions("?b?", "ab"));
	CHECK( matchInstructions("??a", "ab"));
	CHECK(!matchInstructions("?bb", "ab"));
	CHECK( matchInstructions("a??b", "ab"));
	CHECK( matchInstructions("a???", "ab"));
	CHECK( matchInstructions("???b", "ab"));
	CHECK(!matchInstructions("???a", "ab"));
	CHECK( matchInstructions("a?a?", "ab"));
	CHECK( matchInstructions("?", "rgb"));
	CHECK( matchInstructions("?g", "rgb"));
	CHECK(!matchInstructions("r?", "gbr"));
	CHECK( matchInstructions("r?b", "rgb"));
	CHECK(!matchInstructions("?g?", "gbr"));
	CHECK( matchInstructions("?g??", "rgb"));
	CHECK(!matchInstructions("?g?g", "rgb"));
	CHECK( matchInstructions("r?b?g?", "rgb"));
	CHECK( matchInstructions("?g?r??", "rgb"));
	CHECK( matchInstructions("rgbrg?????", "rgb"));
	CHECK( matchInstructions("rg?????gbr", "rgb"));
	CHECK( matchInstructions("??????????", "rbg"));
}

TEST_CASE("matchPatternPartially")
{
	CHECK(!matchPatternPartially("rro???g?g?????r???????g???yy?v?o???vb?g???y??v?or????r?o????????r??v?r", "r"));
	CHECK( matchPatternPartially("rro???g?g?????r???????g???yy?v?o???vb?g???y??v?or????r?o????????r??v?r", "rro???g?g?????r?"));
}

TEST_CASE("matchPattern")
{
	CHECK(matchPattern("a", "a"));
	CHECK(matchPattern("aa", "a"));
	CHECK(matchPattern("aaa", "a"));

	CHECK(matchPattern("rgbrgbrgbr", "rgb"));
	CHECK(matchPattern("?rv", "?r"));
	CHECK(matchPattern("o??v???y", "o??v?"));
	CHECK(matchPattern("??bg?v??", "??bg"));
	CHECK(matchPattern("??b?????", "?"));
	CHECK(matchPattern("???", "?"));
}

TEST_CASE("matchPattern2")
{
	CHECK(matchPattern("a", "a"));
	CHECK(matchPattern("aa", "a"));
	CHECK(matchPattern("aaa", "a"));

	CHECK(matchPattern("rgbrgbrgbr", "rgb"));
	CHECK(matchPattern("?rv", "?r"));
	CHECK(matchPattern("o??v???y", "o??v?"));
	CHECK(matchPattern("??bg?v??", "??bg"));
	CHECK(matchPattern("??b?????", "?"));
	CHECK(matchPattern("???", "?"));
}

TEST_CASE("findFewestNumberOfInstructions")
{
	CHECK(findFewestNumberOfInstructions("a") == 1);
	CHECK(findFewestNumberOfInstructions("aa") == 1);
	CHECK(findFewestNumberOfInstructions("aaa") == 1);

	CHECK(findFewestNumberOfInstructions("ab") == 2);
	CHECK(findFewestNumberOfInstructions("abab") == 2);

	CHECK(findFewestNumberOfInstructions("?b") == 1);
	CHECK(findFewestNumberOfInstructions("a?a?") == 1);
	CHECK(findFewestNumberOfInstructions("aba?") == 2);

	CHECK(findFewestNumberOfInstructions("rgbrgbrgbr") == 3);
	CHECK(findFewestNumberOfInstructions("?rv") == 2);
	CHECK(findFewestNumberOfInstructions("o??v???y") == 5);
	CHECK(findFewestNumberOfInstructions("??bg?v??") == 4);
	CHECK(findFewestNumberOfInstructions("??b?????") == 1);
	CHECK(findFewestNumberOfInstructions("???") == 1);
}

TEST_CASE("findFewestNumberOfInstructionsFaster")
{
	CHECK(findFewestNumberOfInstructionsFaster("a") == 1);
	CHECK(findFewestNumberOfInstructionsFaster("aa") == 1);
	CHECK(findFewestNumberOfInstructionsFaster("aaa") == 1);

	CHECK(findFewestNumberOfInstructionsFaster("ab") == 2);
	CHECK(findFewestNumberOfInstructionsFaster("abab") == 2);

	CHECK(findFewestNumberOfInstructionsFaster("?b") == 1);
	CHECK(findFewestNumberOfInstructionsFaster("a?a?") == 1);
	CHECK(findFewestNumberOfInstructionsFaster("aba?") == 2);

	CHECK(findFewestNumberOfInstructionsFaster("rgbrgbrgbr") == 3);
	CHECK(findFewestNumberOfInstructionsFaster("?rv") == 2);
	CHECK(findFewestNumberOfInstructionsFaster("o??v???y") == 5);
	CHECK(findFewestNumberOfInstructionsFaster("??bg?v??") == 4);
	CHECK(findFewestNumberOfInstructionsFaster("??b?????") == 1);
	CHECK(findFewestNumberOfInstructionsFaster("???") == 1);

	CHECK(findFewestNumberOfInstructionsFaster("rro???g?g?????r???????g???yy?v?o???vb?g???y??v?or????r?o????????r??v?r") == 16);
}

TEST_CASE("findFewestNumberOfInstructionsVeryFast")
{
	CHECK(findFewestNumberOfInstructionsVeryFast("a") == 1);
	CHECK(findFewestNumberOfInstructionsVeryFast("aa") == 1);
	CHECK(findFewestNumberOfInstructionsVeryFast("aaa") == 1);

	CHECK(findFewestNumberOfInstructionsVeryFast("ab") == 2);
	CHECK(findFewestNumberOfInstructionsVeryFast("abab") == 2);

	CHECK(findFewestNumberOfInstructionsVeryFast("?b") == 1);
	CHECK(findFewestNumberOfInstructionsVeryFast("a?a?") == 1);
	CHECK(findFewestNumberOfInstructionsVeryFast("aba?") == 2);

	CHECK(findFewestNumberOfInstructionsVeryFast("rgbrgbrgbr") == 3);
	CHECK(findFewestNumberOfInstructionsVeryFast("?rv") == 2);
	CHECK(findFewestNumberOfInstructionsVeryFast("o??v???y") == 5);
	CHECK(findFewestNumberOfInstructionsVeryFast("??bg?v??") == 4);
	CHECK(findFewestNumberOfInstructionsVeryFast("??b?????") == 1);
	CHECK(findFewestNumberOfInstructionsVeryFast("???") == 1);

	CHECK(findFewestNumberOfInstructionsVeryFast("rro???g?g?????r???????g???yy?v?o???vb?g???y??v?or????r?o????????r??v?r") == 16);
}

#else // #ifdef AOC_TEST_SOLUTION

class PerilousPier : public PuzzleSolution<size_t>
{
private:
	size_t answer1() override;
	size_t answer2() override;

private:
	BoundedGrid2D<char> map_;
};

size_t PerilousPier::answer1()
{
	size_t sum = 0;

	for(const auto& line : input())
		sum += findFewestNumberOfInstructions(line);

	return sum;
}

size_t PerilousPier::answer2()
{
	string barcode;

	for(const auto& line : input())
		barcode += line;

	return findFewestNumberOfInstructionsVeryFast(barcode);
}

int main(int argc, char* argv[])
{
	return PerilousPier().run((argc > 1) ? argv[1] : "202604.txt");
}

#endif // #ifdef AOC_TEST_SOLUTION

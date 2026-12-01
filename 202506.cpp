#include "aoc.h"

#ifdef AOC_TEST_SOLUTION
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"
#endif

using namespace fmt;
using namespace aoc;
using namespace std;

void parseValues(const string& line,
                 vector<long long>& values)
{
	values.clear();

	istringstream iss(line);
	long long value = 0;

	while(iss >> value)
		values.push_back(value);
}

void parseOps(const string& line,
              vector<char>& ops)
{
	ops.clear();

	vector<string> tokens = StringUtils::tokenize(line, ' ', true, true);

	for(const string& token : tokens)
	{
		AOC_ASSERT(token.size() == 1);

		ops.push_back(token[0]);
	}
}

void parseInput(const vector<string>& lines,
                BoundedGrid2D<long long>& values,
                vector<char>& ops)
{
	AOC_ASSERT(lines.size() >= 2);

	vector<long long> row;
	parseValues(lines[0], row);

	size_t width = row.size();
	size_t height = lines.size() - 1;

	values.reset(width, height, 0);

	for(size_t x=0; x<width; ++x)
		values.setCell(x, 0, row[x]);

	for(size_t y=0; y<height-1; ++y)
	{
		parseValues(lines[y+1], row);

		for(size_t x=0; x<width; ++x)
			values.setCell(x, y+1, row[x]);
	}

	parseOps(lines[height], ops);

	AOC_ASSERT(values.width() == ops.size());
}

long long solveProblem(size_t x,
                       const BoundedGrid2D<long long>& values,
                       const vector<char>& ops)
{
	AOC_ASSERT(values.width() == ops.size());
	AOC_ASSERT(x >= 0 && x < values.width());
	AOC_ASSERT(ops[x] == '+' || ops[x] == '*');

	long long answer = (ops[x] == '+') ? 0ll : 1ll;

	for(size_t y=0; y<values.height(); ++y)
	{
		if(ops[x] == '+')
			answer += values.cell(x, y);
		else
			answer *= values.cell(x, y);
	}

	return answer;
}

long long findGrandTotal(const BoundedGrid2D<long long>& values,
                         const vector<char>& ops)
{
	long long grandTotal = 0;

	for(size_t x=0; x<values.width(); ++x)
		grandTotal += solveProblem(x, values, ops);

	return grandTotal;
}

long long solveProblem2(size_t x, size_t numDigits,
                        const BoundedGrid2D<char>& worksheet)
{
	AOC_ASSERT(x >= 0 && x < worksheet.width());
	AOC_ASSERT(worksheet.height() > 1);

	const char op = worksheet.cell(x, worksheet.height()-1);

	AOC_ASSERT((op == '+') || (op == '*'));

	long long answer = (op == '+') ? 0ll : 1ll;

	for(size_t i=x; i<x+numDigits; ++i)
	{
		string value;

		for(size_t j=0; j<worksheet.height()-1; ++j)
		{
			if(!isdigit(worksheet.cell(i, j)))
				continue;

			value += worksheet.cell(i, j);
		}

		if(op == '+')
			answer += stoll(value);
		else
			answer *= stoll(value);
	}

	return answer;
}

long long findGrandTotal2(const BoundedGrid2D<char>& worksheet)
{
	AOC_ASSERT(worksheet.height() > 1);

	vector<size_t> xs;

	for(size_t x=0; x<worksheet.width(); ++x)
	{
		const char op = worksheet.cell(x, worksheet.height()-1);

		if(op == '+' || op == '*')
			xs.push_back(x);
	}

	long long grandTotal = 0;

	for(size_t i=0; i<xs.size(); ++i)
		if(i < xs.size()-1)
			grandTotal += solveProblem2(xs[i], xs[i+1]-xs[i]-1, worksheet);
		else
			grandTotal += solveProblem2(xs[i], worksheet.width()-xs[i], worksheet);

	return grandTotal;
}

#ifdef AOC_TEST_SOLUTION

TEST_CASE("parseValues")
{
	const vector<string> lines =
	{
		"123 328  51 64 ",
		" 45 64  387 23 ",
		"  6 98  215 314",
	};

	vector<long long> values;

	parseValues(lines[0], values);
	CHECK(values == vector<long long>{123, 328, 51, 64});

	parseValues(lines[1], values);
	CHECK(values == vector<long long>{45, 64, 387, 23});

	parseValues(lines[2], values);
	CHECK(values == vector<long long>{6, 98, 215, 314});
}

TEST_CASE("parseOps")
{
	const vector<string> lines =
	{
		"*   +   *   +  ",
	};

	vector<char> ops;
	parseOps(lines[0], ops);
	CHECK(ops == vector<char>{'*', '+', '*', '+'});
}

TEST_CASE("parseInput")
{
	const vector<string> lines =
	{
		"123 328  51 64 ",
		" 45 64  387 23 ",
		"  6 98  215 314",
		"*   +   *   +  ",
	};

	BoundedGrid2D<long long> values;
	vector<char> ops;

	parseInput(lines, values, ops);

	CHECK(values.width() == 4);
	CHECK(values.height() == 3);
	CHECK(ops.size() == 4);

	CHECK(values.cell(0, 0) == 123);
	CHECK(values.cell(1, 0) == 328);
	CHECK(values.cell(2, 0) == 51);
	CHECK(values.cell(3, 0) == 64);

	CHECK(values.cell(0, 1) == 45);
	CHECK(values.cell(1, 1) == 64);
	CHECK(values.cell(2, 1) == 387);
	CHECK(values.cell(3, 1) == 23);

	CHECK(values.cell(0, 2) == 6);
	CHECK(values.cell(1, 2) == 98);
	CHECK(values.cell(2, 2) == 215);
	CHECK(values.cell(3, 2) == 314);
}

TEST_CASE("solveProblem")
{
	const vector<string> lines =
	{
		"123 328  51 64 ",
		" 45 64  387 23 ",
		"  6 98  215 314",
		"*   +   *   +  ",
	};

	BoundedGrid2D<long long> values;
	vector<char> ops;

	parseInput(lines, values, ops);

	CHECK(solveProblem(0, values, ops) == 33210);
	CHECK(solveProblem(1, values, ops) == 490);
	CHECK(solveProblem(2, values, ops) == 4243455);
	CHECK(solveProblem(3, values, ops) == 401);
}

TEST_CASE("findGrandTotal")
{
	const vector<string> lines =
	{
		"123 328  51 64 ",
		" 45 64  387 23 ",
		"  6 98  215 314",
		"*   +   *   +  ",
	};

	BoundedGrid2D<long long> values;
	vector<char> ops;

	parseInput(lines, values, ops);

	CHECK(findGrandTotal(values, ops) == 4277556);
}

TEST_CASE("solveProblem2")
{
	const vector<string> lines =
	{
		"123 328  51 64 ",
		" 45 64  387 23 ",
		"  6 98  215 314",
		"*   +   *   +  ",
	};

	BoundedGrid2D<char> worksheet(lines);

	CHECK(solveProblem2(0, 3, worksheet) == 8544);
	CHECK(solveProblem2(4, 3, worksheet) == 625);
	CHECK(solveProblem2(8, 3, worksheet) == 3253600);
	CHECK(solveProblem2(12, 3, worksheet) == 1058);
}

TEST_CASE("findGrandTotal2")
{
	const vector<string> lines =
	{
		"123 328  51 64 ",
		" 45 64  387 23 ",
		"  6 98  215 314",
		"*   +   *   +  ",
	};

	BoundedGrid2D<char> worksheet(lines);

	CHECK(findGrandTotal2(worksheet) == 3263827);
}

#else // #ifdef AOC_TEST_SOLUTION

class TrashCompactor : public PuzzleSolution<long long>
{
private:
	void processInput(const string& puzzleInputFilePath) override;
	long long answer1() override;
	long long answer2() override;

private:
	BoundedGrid2D<long long> values_;
	vector<char> ops_;
	BoundedGrid2D<char> worksheet_;
};

void TrashCompactor::processInput(const string& puzzleInputFilePath)
{
	PuzzleSolution::processInput(puzzleInputFilePath);

	parseInput(input(), values_, ops_);

	worksheet_.reset(input());
}

long long TrashCompactor::answer1()
{
	return findGrandTotal(values_, ops_);
}

long long TrashCompactor::answer2()
{
	return findGrandTotal2(worksheet_);
}

int main(int argc, char* argv[])
{
	return TrashCompactor().run((argc > 1) ? argv[1] : "202506.txt");
}

#endif // #ifdef AOC_TEST_SOLUTION

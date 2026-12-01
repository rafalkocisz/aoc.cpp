#include "aoc.h"

#ifdef AOC_TEST_SOLUTION
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"
#endif

using namespace fmt;
using namespace aoc;
using namespace std;

constexpr size_t maxDialNumber = 99;
constexpr size_t numDialNumbers = maxDialNumber + 1;
constexpr size_t defaultDialNumber = 50;

class Rotation
{
	friend bool operator==(const Rotation&,
	                       const Rotation&) = default;

public:
	Rotation(Side side, size_t numClicks)
		: side_(side)
		, numClicks_(numClicks)
	{
	}

public:
	string toString() const
	{
		return format("{}{}",
		              side_ == Side::Left ? "L" : "R",
		              to_string(numClicks_));
	}

public:
	Side side_;
	size_t numClicks_;
};

Rotation parseRotation(const string& rotationStr)
{
	static const regex rotationRegex(R"((L|R)(\d+))");

	smatch rotationMatch;

	if(regex_match(rotationStr,
	               rotationMatch,
	               rotationRegex))
	{
		constexpr size_t expectedRotationMatchSize = 3;

		AOC_ENFORCE(rotationMatch.size() == expectedRotationMatchSize);

		const string& sideTag = rotationMatch[1].str();
		const size_t numClicks = stoi(rotationMatch[2].str());

		AOC_ENFORCE(sideTag.size() == 1);
		AOC_ENFORCE(sideTag[0] == 'L' || sideTag[0] == 'R');

		switch(sideTag[0])
		{
			case 'L': return Rotation(Side::Left, numClicks);
			case 'R': return Rotation(Side::Right, numClicks);
		}
	}
	else
		panic(format("invalid rotation string: '{}'", rotationStr));

	return Rotation(Side::Left, 0);
}

vector<Rotation> parseRotations(const vector<string>& lines)
{
	vector<Rotation> rotations;

	for(const auto& line : lines)
		rotations.push_back(parseRotation(line));

	return rotations;
}

class Dial
{
public:
	explicit Dial(size_t pointingAt=defaultDialNumber)
		: pointingAt_(pointingAt)
	{
		AOC_ASSERT(pointingAt_ <= maxDialNumber);
	}

public:
	size_t pointingAt() const
	{
		AOC_ASSERT(pointingAt_ <= maxDialNumber);

		return pointingAt_;
	}

public:
	void set(size_t pointingAt)
	{
		AOC_ASSERT(pointingAt_ <= maxDialNumber);

		pointingAt_ = pointingAt;
	}

	size_t turnLeft(size_t numClicks)
	{
		numClicks %= numDialNumbers;

		if(pointingAt_ >= numClicks)
			return (pointingAt_ = pointingAt_ - numClicks);
		else
			return (pointingAt_ = (pointingAt_ + numDialNumbers) - numClicks);
	}

	size_t turnRight(size_t numClicks)
	{
		numClicks %= numDialNumbers;

		if((pointingAt_ + numClicks) <= maxDialNumber)
			return (pointingAt_ = pointingAt_ + numClicks);
		else
			return (pointingAt_ = (pointingAt_ + numClicks) - numDialNumbers);
	}

	size_t turn(const Rotation& rotation)
	{
		return rotation.side_ == Side::Left ? turnLeft(rotation.numClicks_)
		                                    : turnRight(rotation.numClicks_);
	}

	size_t findPassword(const vector<Rotation>& rotations)
	{
		size_t password = 0;

		for(const auto& rotation : rotations)
		{
			turn(rotation);

			if(pointingAt_ == 0)
				++password;
		}

		return password;
	}

	size_t findPassword2(const vector<Rotation>& rotations)
	{
		size_t password = 0;

		for(const auto& rotation : rotations)
		{
			if(rotation.side_ == Side::Left)
			{
				for(size_t i=0; i<rotation.numClicks_; ++i)
				{
					turnLeft(1);

					if(pointingAt_ == 0)
						++password;
				}
			}
			else
			{
				AOC_ASSERT(rotation.side_ == Side::Right);

				for(size_t i=0; i<rotation.numClicks_; ++i)
				{
					turnRight(1);

					if(pointingAt_ == 0)
						++password;
				}
			}
		}

		return password;
	}

private:
	size_t pointingAt_;
};

#ifdef AOC_TEST_SOLUTION

TEST_CASE("Rotation")
{
	SUBCASE("Rotation")
	{
		Rotation r8(Side::Right, 8);
		CHECK(r8.side_ == Side::Right);
		CHECK(r8.numClicks_ == 8);
		CHECK(r8.toString() == "R8");

		Rotation l19(Side::Left, 19);
		CHECK(l19.side_ == Side::Left);
		CHECK(l19.numClicks_ == 19);
		CHECK(l19.toString() == "L19");
	}
}

TEST_CASE("parseRotation")
{
	CHECK(parseRotation("L68") == Rotation(Side::Left, 68));
	CHECK(parseRotation("L30") == Rotation(Side::Left, 30));
	CHECK(parseRotation("R48") == Rotation(Side::Right, 48));
	CHECK(parseRotation("L5") == Rotation(Side::Left, 5));
	CHECK(parseRotation("R60") == Rotation(Side::Right, 60));
	CHECK(parseRotation("L55") == Rotation(Side::Left, 55));
	CHECK(parseRotation("L1") == Rotation(Side::Left, 1));
	CHECK(parseRotation("L99") == Rotation(Side::Left, 99));
	CHECK(parseRotation("R14") == Rotation(Side::Right, 14));
	CHECK(parseRotation("L82") == Rotation(Side::Left, 82));
	CHECK_THROWS_WITH_AS(parseRotation("L"), "invalid rotation string: 'L'", runtime_error);
	CHECK_THROWS_WITH_AS(parseRotation("L-1"), "invalid rotation string: 'L-1'", runtime_error);
	CHECK_THROWS_WITH_AS(parseRotation("R"), "invalid rotation string: 'R'", runtime_error);
	CHECK_THROWS_WITH_AS(parseRotation("Rabc"), "invalid rotation string: 'Rabc'", runtime_error);
	CHECK_THROWS_WITH_AS(parseRotation("xyz"), "invalid rotation string: 'xyz'", runtime_error);
}

TEST_CASE("parseRotations")
{
	const vector<string> lines =
	{
		"L68",
		"L30",
		"R48",
		"L5",
		"R60",
		"L55",
		"L1",
		"L99",
		"R14",
		"L82",
	};

	const auto rotations = parseRotations(lines);

	CHECK(rotations.size() == 10);
	CHECK(rotations[0] == Rotation(Side::Left, 68));
	CHECK(rotations[1] == Rotation(Side::Left, 30));
	CHECK(rotations[2] == Rotation(Side::Right, 48));
	CHECK(rotations[3] == Rotation(Side::Left, 5));
	CHECK(rotations[4] == Rotation(Side::Right, 60));
	CHECK(rotations[5] == Rotation(Side::Left, 55));
	CHECK(rotations[6] == Rotation(Side::Left, 1));
	CHECK(rotations[7] == Rotation(Side::Left, 99));
	CHECK(rotations[8] == Rotation(Side::Right, 14));
	CHECK(rotations[9] == Rotation(Side::Left, 82));
}

TEST_CASE("Dial")
{
	SUBCASE("Dial")
	{
		Dial d;
		CHECK(d.pointingAt() == defaultDialNumber);
		
		Dial d0(0);
		CHECK(d0.pointingAt() == 0);

		Dial d1(1);
		CHECK(d1.pointingAt() == 1);

		Dial d50(50);
		CHECK(d50.pointingAt() == 50);

		Dial d99(99);
		CHECK(d99.pointingAt() == 99);
	}

	SUBCASE("turnLeft")
	{
		Dial d;

		CHECK(d.turnLeft(1) == 49);
		CHECK(d.turnLeft(49) == 0);
		CHECK(d.turnLeft(1) == 99);
		CHECK(d.turnLeft(0) == 99);

		d.set(5);
		CHECK(d.turnLeft(10) == 95);
	}

	SUBCASE("turnRight")
	{
		Dial d;

		CHECK(d.turnRight(1) == 51);
		CHECK(d.turnRight(48) == 99);
		CHECK(d.turnRight(1) == 0);
		CHECK(d.turnRight(0) == 0);

		d.set(95);
		CHECK(d.turnRight(10) == 5);
	}

	SUBCASE("turn")
	{
		Dial d;

		// L68
		CHECK(d.turn(Rotation(Side::Left, 68)) == 82);
		// L30
		CHECK(d.turn(Rotation(Side::Left, 30)) == 52);
		// R48
		CHECK(d.turn(Rotation(Side::Right, 48)) == 0);
		// L5
		CHECK(d.turn(Rotation(Side::Left, 5)) == 95);
		// R60
		CHECK(d.turn(Rotation(Side::Right, 60)) == 55);
		// L55
		CHECK(d.turn(Rotation(Side::Left, 55)) == 0);
		// L1
		CHECK(d.turn(Rotation(Side::Left, 1)) == 99);
		// L99
		CHECK(d.turn(Rotation(Side::Left, 99)) == 0);
		// R14
		CHECK(d.turn(Rotation(Side::Right, 14)) == 14);
		// L82
		CHECK(d.turn(Rotation(Side::Left, 82)) == 32);
	}

	SUBCASE("findPassword")
	{
		const vector<string> lines =
		{
			"L68",
			"L30",
			"R48",
			"L5",
			"R60",
			"L55",
			"L1",
			"L99",
			"R14",
			"L82",
		};

		const auto rotations = parseRotations(lines);

		Dial dial;

		CHECK(dial.findPassword(rotations) == 3);
	}

	SUBCASE("findPassword2")
	{
		const vector<string> lines =
		{
			"L68",
			"L30",
			"R48",
			"L5",
			"R60",
			"L55",
			"L1",
			"L99",
			"R14",
			"L82",
		};

		const auto rotations = parseRotations(lines);

		Dial dial;

		CHECK(dial.findPassword2(rotations) == 6);
	}
}

#else // #ifdef AOC_TEST_SOLUTION

class SecretEntrance : public PuzzleSolution<size_t>
{
private:
	void processInput(const string& puzzleInputFilePath) override;
	size_t answer1() override;
	size_t answer2() override;

private:
	vector<Rotation> rotations_;
};

void SecretEntrance::processInput(const string& puzzleInputFilePath)
{
	PuzzleSolution::processInput(puzzleInputFilePath);

	rotations_ = parseRotations(input());
}

size_t SecretEntrance::answer1()
{
	Dial dial;

	return dial.findPassword(rotations_);
}

size_t SecretEntrance::answer2()
{
	Dial dial;

	return dial.findPassword2(rotations_);
}

int main(int argc, char* argv[])
{
	return SecretEntrance().run((argc > 1) ? argv[1] : "202501.txt");
}

#endif // #ifdef AOC_TEST_SOLUTION

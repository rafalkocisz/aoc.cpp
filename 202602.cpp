#include "aoc.h"

#ifdef AOC_TEST_SOLUTION
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest/doctest.h"
#endif

using namespace fmt;
using namespace aoc;
using namespace std;

bool isValidWaypoint(char waypoint)
{
	return waypoint == 'r' || // red
	       waypoint == 'o' || // orange
	       waypoint == 'y' || // yellow
	       waypoint == 'g' || // green
	       waypoint == 'b' || // blue
	       waypoint == 'v';   // violet
}

int waypointToIndex(char waypoint)
{
	if     (waypoint == 'r')
		return 0;
	else if(waypoint == 'o')
		return 1;
	else if(waypoint == 'y')
		return 2;
	else if(waypoint == 'g')
		return 3;
	else if(waypoint == 'b')
		return 4;
	else if(waypoint == 'v')
		return 5;

	return -1;
}

int distance(char waypoint1, char waypoint2)
{
	constexpr int numColors = 6;

	const int d = waypointToIndex(waypoint2) -
	              waypointToIndex(waypoint1);

	return d > 0 ? d : numColors + d;
}

int numWaypoints(const string& program, char waypoint)
{
	return count(program.begin(), program.end(), waypoint);
}

string rearrangeProgramToMaximizeTravelDistance(const string& program)
{
	string output;

	map<char, int> waypointCounters;

	const vector<char> waypoints({ 'r', 'o', 'y', 'g', 'b', 'v' });

	for(const char waypoint : waypoints)
	{
		const int counter = numWaypoints(program, waypoint);

		if(counter > 0)
			waypointCounters[waypoint] = counter;
	}

	char waypoint1 = 'r';
	char waypoint2 = waypoints[0];

	while(!waypointCounters.empty())
	{
		int maxDistance = -1;

		waypoint2 = waypoints[0];

		for(const char waypoint : waypoints)
		{
			if(waypointCounters.count(waypoint))
			{
				int d = distance(waypoint1, waypoint);

				if(d > maxDistance)
				{
					maxDistance = d;
					waypoint2 = waypoint;
				}
			}
		}

		output += string(waypointCounters[waypoint2], waypoint2);

		waypointCounters.erase(waypoint2);

		waypoint1 = waypoint2;
	}

	return output;
}

class Robot
{
public:
	static int travel(const string& program);
	static int travelFarthest(const string& program);
};

int Robot::travel(const string& program)
{
	AOC_ENFORCE(program.size() > 0);

	char waypoint1 = 'r';
	char waypoint2 = program[0];

	AOC_ENFORCE(isValidWaypoint(waypoint2));

	int totalDistance = distance(waypoint1, waypoint2);

	for(int i=1; i<program.size(); ++i)
	{
		waypoint1 = waypoint2;
		waypoint2 = program[i];

		AOC_ENFORCE(isValidWaypoint(waypoint2));

		totalDistance += distance(waypoint1, waypoint2);
	}

	return totalDistance;
}

int Robot::travelFarthest(const string& program)
{
	return travel(rearrangeProgramToMaximizeTravelDistance(program));
}

#ifdef AOC_TEST_SOLUTION

TEST_CASE("waypointToIndex")
{
	CHECK(waypointToIndex('r') == 0);
	CHECK(waypointToIndex('o') == 1);
	CHECK(waypointToIndex('y') == 2);
	CHECK(waypointToIndex('g') == 3);
	CHECK(waypointToIndex('b') == 4);
	CHECK(waypointToIndex('v') == 5);
	CHECK(waypointToIndex('w') == -1);
}

TEST_CASE("distance")
{
	CHECK(distance('r', 'o') == 1);
	CHECK(distance('o', 'b') == 3);
	CHECK(distance('b', 'b') == 6);
	CHECK(distance('b', 'v') == 1);
	CHECK(distance('v', 'b') == 5);
}

TEST_CASE("numWaypoints")
{
	CHECK(numWaypoints("rybryb", 'r') == 2);
	CHECK(numWaypoints("rybryb", 'y') == 2);
	CHECK(numWaypoints("rybryb", 'b') == 2);
	CHECK(numWaypoints("vrvbvg", 'r') == 1);
	CHECK(numWaypoints("vrvbvg", 'v') == 3);
	CHECK(numWaypoints("vrvbvg", 'b') == 1);
	CHECK(numWaypoints("vrvbvg", 'g') == 1);
}

TEST_CASE("rearrangeProgramToMaximizeTravelDistance")
{
	CHECK(rearrangeProgramToMaximizeTravelDistance("rybryb") == "rrbbyy");
	CHECK(rearrangeProgramToMaximizeTravelDistance("vrvbvg") == "rvvvbg");
}

TEST_CASE("Robot")
{
	SUBCASE("travel")
	{
		CHECK(Robot::travel("obbvb") == 16);
		CHECK(Robot::travel("roygbv") == 11);
		CHECK(Robot::travel("vbgyor") == 30);
		CHECK(Robot::travel("vvvvvv") == 35);
	}

	SUBCASE("travelFarthest")
	{
		CHECK(Robot::travelFarthest("rybryb") == 32);
		CHECK(Robot::travelFarthest("vrvbvg") == 33);
		CHECK(Robot::travelFarthest("groovyyoyo") == 55);
		CHECK(Robot::travelFarthest("roygbvroygbvroygbv") == 103);
	}
}

#else // #ifdef AOC_TEST_SOLUTION

class FulminatingFarmland : public PuzzleSolution<int>
{
private:
	int answer1() override;
	int answer2() override;
};

int FulminatingFarmland::answer1()
{
	AOC_ENFORCE(input().size() == 1);

	return Robot::travel(input()[0]);
}

int FulminatingFarmland::answer2()
{
	AOC_ENFORCE(input().size() == 1);

	return Robot::travelFarthest(input()[0]);
}

int main(int argc, char* argv[])
{
	return FulminatingFarmland().run((argc > 1) ? argv[1] : "202602.txt");
}

#endif // #ifdef AOC_TEST_SOLUTION

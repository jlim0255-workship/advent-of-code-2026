#include <algorithm>
#include <fstream>
#include <print>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

vector<string> ReadLines(const string& file_name) {
  ifstream file{file_name};
  if (!file) {
    throw runtime_error("Failed to open " + file_name);
  }

  vector<string> lines{};
  string line{};

  while (getline(file, line)) {
    lines.push_back(line);
  }

  return lines;
}

int Part1(const vector<string>& lines) {
  const string input{lines[0]};

  const string sequence{"roygbv"};
  array<int, 26> waypoints{};
  for (size_t i{0}; i < sequence.size(); ++i) {
    waypoints[static_cast<size_t>(sequence[i] - 'a')] = static_cast<int>(i + 1);
  }

  int distance{0};
  char previous{'r'};
  for (const char current : input) {
    const int difference{waypoints[static_cast<size_t>(current - 'a')] -
                         waypoints[static_cast<size_t>(previous - 'a')]};
    if (difference > 0) {
      distance += difference;
    } else {
      distance += 6 + difference;
    }
    previous = current;
  }

  return distance;
}

int Part2(const vector<string>& lines) {
  string input{lines[0]};

  const string sequence{"rvbgyo"};
  array<int, 26> waypoints{};
  for (size_t i{0}; i < sequence.size(); ++i) {
    waypoints[static_cast<size_t>(sequence[i] - 'a')] = static_cast<int>(i + 1);
  }

  std::sort(input.begin(), input.end(), [&waypoints](char a, char b) {
    return waypoints[static_cast<size_t>(a - 'a')] <
           waypoints[static_cast<size_t>(b - 'a')];
  });

  const string sequence2{"roygbv"};
  array<int, 26> waypoints2{};
  for (size_t i{0}; i < sequence2.size(); ++i) {
    waypoints2[static_cast<size_t>(sequence2[i] - 'a')] =
        static_cast<int>(i + 1);
  }

  int distance{0};
  char previous{'r'};
  for (const char current : input) {
    const int difference{waypoints2[static_cast<size_t>(current - 'a')] -
                         waypoints2[static_cast<size_t>(previous - 'a')]};
    if (difference > 0) {
      distance += difference;
    } else {
      distance += 6 + difference;
    }
    previous = current;
  }

  return distance;
}

int main() {
  const vector<string> lines = ReadLines("input.txt");

  println("Part 1: {}", Part1(lines));
  println("Part 2: {}", Part2(lines));

  return 0;
}

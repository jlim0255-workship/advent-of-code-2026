#include <fstream>
#include <functional>
#include <print>
#include <queue>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

vector<string> readLines(const string& fileName) {
  ifstream file{fileName};
  if (!file) {
    throw runtime_error("Failed to open " + fileName);
  }

  vector<string> lines{};
  string line{};

  while (getline(file, line)) {
    lines.push_back(line);
  }

  return lines;
}

int part1(const vector<string>& lines) {
  unordered_map<string, int> counts{};
  for (const string& id : lines) {
    ++counts[id];
  }

  priority_queue<pair<int, string>, vector<pair<int, string>>,
                 greater<pair<int, string>>>
      minHeap{};
  constexpr int k{3};
  for (const pair<const string, int>& count : counts) {
    minHeap.emplace(count.second, move(count.first));
    if (minHeap.size() > k) {
      minHeap.pop();
    }
  }

  vector<int> ids{};
  while (!minHeap.empty()) {
    ids.push_back(stoi(minHeap.top().second));
    minHeap.pop();
  }

  int result{1};
  for (int id : ids) {
    result *= id;
  }

  return result;
}

int part2([[maybe_unused]] const vector<string>& lines) {
  unordered_map<string, int> counts{};
  for (const string& id : lines) {
    ++counts[id];
  }

  priority_queue<pair<int, string>> maxHeap{};
  constexpr int k{3};
  for (const pair<const string, int>& count : counts) {
    maxHeap.emplace(count.second, move(count.first));
    if (maxHeap.size() > k) {
      maxHeap.pop();
    }
  }

  vector<int> ids{};
  while (!maxHeap.empty()) {
    ids.push_back(stoi(maxHeap.top().second));
    maxHeap.pop();
  }

  int result{1};
  for (int id : ids) {
    result *= id;
  }

  return result;
}

int main() {
  const vector<string> lines = readLines("input.txt");

  println("Part 1: {}", part1(lines));
  println("Part 2: {}", part2(lines));

  return 0;
}

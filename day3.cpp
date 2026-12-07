#include <cstddef>
#include <fstream>
#include <print>
#include <ranges>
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
  int total_squares{0};

  for (auto [i, line] : lines | views::enumerate | views::as_const) {
    for (auto [j, ch] : line | views::enumerate | views::as_const) {
      if (ch != '#') {
        continue;
      }

      for (ptrdiff_t k{j + 1}; k < ssize(line); ++k) {
        const char top_right_ch{line[static_cast<size_t>(k)]};

        if (top_right_ch != '#') {
          continue;
        }

        const ptrdiff_t diff{k - j};

        if (i + diff >= ssize(lines)) {
          continue;
        }

        const char bottom_left_ch{
            lines[static_cast<size_t>(i + diff)][static_cast<size_t>(j)]};
        const char bottom_right_ch{
            lines[static_cast<size_t>(i + diff)][static_cast<size_t>(k)]};

        if (bottom_left_ch == '#' && bottom_right_ch == '#') {
          ++total_squares;
        }
      }
    }
  }

  return total_squares;
}

int Part2(const vector<string>& lines) {
  int total_squares{0};

  for (auto [i, line] : lines | views::enumerate | views::as_const) {
    for (auto [j, ch] : line | views::enumerate | views::as_const) {
      if (ch != '#') {
        continue;
      }

      for (ptrdiff_t k{i}; k < ssize(lines); ++k) {
        for (ptrdiff_t l{j + 1}; l < ssize(lines[static_cast<size_t>(k)]);
             ++l) {
          const char top_right_ch{
              lines[static_cast<size_t>(k)][static_cast<size_t>(l)]};

          if (top_right_ch != '#') {
            continue;
          }

          const ptrdiff_t row_diff{k - i};
          const ptrdiff_t col_diff{l - j};

          if ((i + col_diff >= ssize(lines)) || (j - row_diff < 0) ||
              (k + col_diff >= ssize(lines)) || (l - row_diff < 0)) {
            continue;
          }

          const char bottom_left_ch{lines[static_cast<size_t>(i + col_diff)]
                                         [static_cast<size_t>(j - row_diff)]};
          const char bottom_right_ch{lines[static_cast<size_t>(k + col_diff)]
                                          [static_cast<size_t>(l - row_diff)]};

          if (bottom_left_ch == '#' && bottom_right_ch == '#') {
            ++total_squares;
          }
        }
      }
    }
  }

  return total_squares;
}

int main() {
  const vector<string> lines = ReadLines("input.txt");

  println("Part 1: {}", Part1(lines));
  println("Part 2: {}", Part2(lines));

  return 0;
}

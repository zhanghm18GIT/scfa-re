// scfa-re: Supreme Commander: Forged Alliance engine reconstruction.
// Copyright (c) 2025-2026 Draiget and contributors. SPDX-License-Identifier: AGPL-3.0-or-later
/**
 * Whether the tests that a GoogleTest program skipped may be skipped: each needs its row in tests/may-skip.tsv. Without
 * one a skip looks like a pass, and a fault can hide behind it for good.
 *
 * A row is `<test>`, `<system>`, `<when>` and `<why>` with a tab between them. A `*` in the test stands for any
 * letters. tests/launch/SkipRules.cpp checks the rows, and docs/development/COMMANDS.md says how to write one.
 */
#pragma once

#include <algorithm>
#include <array>
#include <cstdio>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace scfa::testwatch
{
  /**
   * When a test may be skipped. GitHub's computers are known, so there a row can say more than "perhaps".
   */
  enum class SkipWhen
  {
    Always,    ///< on every computer with this system
    OnGitHub,  ///< on GitHub's computers, elsewhere perhaps
    Elsewhere, ///< never on GitHub's computers, elsewhere perhaps
    Sometimes, ///< perhaps, on any computer
  };

  inline constexpr std::array<std::string_view, 4> kSkipWhens{"always", "github", "elsewhere", "sometimes"};
  inline constexpr std::array<std::string_view, 7>
    kSkipSystems{"all", "windows", "linux", "macos", "android", "memory", "races"};
  inline constexpr std::array<std::string_view, 3> kSkipProcessors{"x64", "x86", "arm64"};

  struct SkipRow
  {
    int line = 0;
    std::string test;
    std::string system; ///< one of kSkipSystems, or a system with `-` and a processor
    SkipWhen when = SkipWhen::Sometimes;
    std::string why;
  };

  /**
   * Where a program runs: the words that a row's system may be.
   */
  struct SkipPlace
  {
    std::vector<std::string> systems;
    bool github = false;
  };

  struct TestCase
  {
    std::string name;
    bool skipped = false;
    std::string said; ///< of a skipped one
  };

  /**
   * Whether `name` is what `pattern` says; a `*` in it stands for any letters, or none.
   */
  [[nodiscard]] inline bool SkipRowNames(
    const std::string_view pattern,
    const std::string_view name
  ) noexcept
  {
    std::size_t at = 0;
    std::size_t in = 0;
    std::size_t star = pattern.npos;
    std::size_t from = 0;
    while (in < name.size()) {
      if (at < pattern.size() && pattern[at] == '*') {
        star = at++;
        from = in;
      } else if (at < pattern.size() && pattern[at] == name[in]) {
        ++at;
        ++in;
      } else if (star != pattern.npos) {
        at = star + 1;
        in = ++from;
      } else {
        return false;
      }
    }
    return pattern.find_first_not_of('*', at) == pattern.npos;
  }

  /**
   * Whether a row may name this system.
   */
  [[nodiscard]] inline bool IsSkipSystem(
    const std::string_view word
  ) noexcept
  {
    const std::size_t dash = word.find('-');
    return std::ranges::contains(kSkipSystems, word.substr(0, dash)) &&
      (dash == word.npos || std::ranges::contains(kSkipProcessors, word.substr(dash + 1)));
  }

  /**
   * The rows of the list. `wrong` gets a line for each that says nothing useful.
   */
  [[nodiscard]] inline std::vector<SkipRow> ReadSkipRows(
    std::string_view text,
    std::string& wrong
  )
  {
    std::vector<SkipRow> rows;
    for (int line = 1; !text.empty(); ++line) {
      std::string_view rest = text.substr(0, text.find('\n'));
      text.remove_prefix(std::min(text.size(), rest.size() + 1));
      if (rest.ends_with('\r')) {
        rest.remove_suffix(1);
      }
      if (rest.empty() || rest.starts_with('#')) {
        continue;
      }
      std::vector<std::string_view> cells;
      for (std::size_t tab = 0; tab != rest.npos;) {
        tab = rest.find('\t');
        cells.push_back(rest.substr(0, tab));
        rest.remove_prefix(tab == rest.npos ? rest.size() : tab + 1);
      }
      const auto fault = [&wrong, line](const std::string& what) {
        wrong += "tests/may-skip.tsv:" + std::to_string(line) + ": " + what + '\n';
      };
      if (cells.size() != 4) {
        fault("a row has four cells with a tab between them: test, system, when, why");
        continue;
      }
      const auto when = std::ranges::find(kSkipWhens, cells[2]);
      if (!cells[0].contains('.')) {
        fault("\"" + std::string(cells[0]) + "\" is no <Suite>.<Case>");
      } else if (!IsSkipSystem(cells[1])) {
        fault(
          "\"" + std::string(cells[1]) +
          "\" is no system: all, windows, linux, macos or android, also with -x64, -x86 or -arm64, or memory or races"
        );
      } else if (when == kSkipWhens.end()) {
        fault("\"" + std::string(cells[2]) + "\" is none of always, github, elsewhere and sometimes");
      } else if (cells[3].size() < 20) {
        fault("say why in a sentence, not \"" + std::string(cells[3]) + "\"");
      } else {
        rows.push_back(
          {line,
           std::string(cells[0]),
           std::string(cells[1]),
           static_cast<SkipWhen>(when - kSkipWhens.begin()),
           std::string(cells[3])}
        );
      }
    }
    return rows;
  }

  /**
   * GoogleTest's XML without its `&...;`.
   */
  [[nodiscard]] inline std::string PlainXml(
    std::string_view text
  )
  {
    constexpr std::array<std::pair<std::string_view, char>, 5> kLetters{
      {{"&lt;", '<'}, {"&gt;", '>'}, {"&amp;", '&'}, {"&apos;", '\''}, {"&quot;", '"'}}
    };
    std::string plain;
    while (!text.empty()) {
      const auto letter = std::ranges::find_if(kLetters, [text](const auto& one) {
        return text.starts_with(one.first);
      });
      if (letter != kLetters.end()) {
        plain += letter->second;
        text.remove_prefix(letter->first.size());
      } else if (text.starts_with("&#x")) { // a control character, as the end of a line
        plain += ' ';
        text.remove_prefix(std::min(text.size(), text.find(';') + 1));
      } else {
        plain += text.front();
        text.remove_prefix(1);
      }
    }
    return plain;
  }

  /**
   * The tests that ran or were skipped, from GoogleTest's XML; nothing when the file was not written to its end.
   */
  [[nodiscard]] inline std::optional<std::vector<TestCase>> ReadTestCases(
    const std::string_view xml
  )
  {
    const auto cell = [](const std::string_view tag, const std::string_view name) {
      const std::string begin = ' ' + std::string(name) + "=\"";
      const std::size_t at = tag.find(begin);
      if (at == tag.npos) {
        return std::string();
      }
      const std::string_view rest = tag.substr(at + begin.size());
      return PlainXml(rest.substr(0, rest.find('"')));
    };
    std::vector<TestCase> cases;
    bool ended = false;
    for (std::size_t at = xml.find('<'); at != xml.npos; at = xml.find('<', at)) {
      const std::string_view rest = xml.substr(at);
      if (rest.starts_with("<![CDATA[")) { // what a test printed, which may look like XML
        const std::size_t end = rest.find("]]>");
        at = end == rest.npos ? xml.size() : at + end;
        continue;
      }
      const std::string_view tag = rest.substr(0, rest.find('>'));
      at += std::max<std::size_t>(tag.size(), 1);
      if (tag.starts_with("<testcase ") && cell(tag, "status") == "run") {
        cases.push_back({cell(tag, "classname") + '.' + cell(tag, "name"), cell(tag, "result") == "skipped", {}});
      } else if (tag.starts_with("<skipped ") && !cases.empty() && cases.back().said.empty()) {
        cases.back().said = cell(tag, "message");
      } else if (tag == "</testsuites") {
        ended = true;
      }
    }
    return ended ? std::optional(std::move(cases)) : std::nullopt;
  }

  /**
   * What is wrong with the skips of a program that ran here; empty when each has its row and no row is out of date.
   */
  [[nodiscard]] inline std::string JudgeSkips(
    const std::vector<TestCase>& cases,
    const std::vector<SkipRow>& rows,
    const SkipPlace& place
  )
  {
    std::string wrong;
    for (const TestCase& test : cases) {
      const SkipRow* allows = nullptr;
      const SkipRow* forbids = nullptr; // a row whose word does not hold
      for (const SkipRow& row : rows) {
        if (!std::ranges::contains(place.systems, row.system) || !SkipRowNames(row.test, test.name)) {
          continue;
        }
        const bool must = row.when == SkipWhen::Always || (row.when == SkipWhen::OnGitHub && place.github);
        const bool never = row.when == SkipWhen::Elsewhere && place.github;
        (test.skipped ? never : must) ? forbids = &row : allows = &row;
      }
      if (forbids != nullptr) {
        wrong += test.name +
          (test.skipped ? " was skipped on a computer of GitHub, where it has to run: " + test.said
                        : " ran, so its row is out of date") +
          "\n  Correct or delete line " + std::to_string(forbids->line) + " of tests/may-skip.tsv.\n";
      } else if (test.skipped && allows == nullptr) {
        wrong += test.name + " was skipped and no row of tests/may-skip.tsv allows that. It said: " + test.said +
          "\n  Make it run here. If it can't, add a row that says why: " + test.name + "<tab>" + place.systems.back() +
          "<tab>always, github, elsewhere or sometimes<tab>why\n";
      }
    }
    return wrong;
  }
} // namespace scfa::testwatch

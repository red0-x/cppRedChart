// Minimal tests for CsvHandler. Build and run with: make test
#include "../handler.h"
#include <cstdio>
#include <fstream>

static int fails = 0;
#define CHECK(c) do { if (!(c)) { std::fprintf(stderr, "FAIL %s:%d %s\n", __FILE__, __LINE__, #c); ++fails; } } while (0)

static std::string write(const char* name, const char* body) {
    std::string p = std::string("/tmp/redchart_test_") + name + ".csv";
    std::ofstream(p) << body;
    return p;
}

int main() {
    // #2: fetcher output has one header line; the first candle must survive.
    {
        CsvHandler h;
        CHECK(h.load(write("fetch", "Time\tOpen\tHigh\tLow\tClose\tVolume\n"
                                    "2025-01-02 00:00:00\t1\t2\t0.5\t1.5\t100\n"
                                    "2025-01-03 00:00:00\t1.5\t3\t1\t2\t200\n")));
        CHECK(h.Chart.size() == 2);
        CHECK(h.Chart.count(Time{2025, 1, 2, 0, 0, 0}) == 1);
    }
    // Legacy files with a description line plus a header still work.
    {
        CsvHandler h;
        CHECK(h.load("data/example1d.csv"));
        CHECK(!h.Chart.empty());
    }
    // #3 and #14: malformed and truncated rows are skipped, not fatal or garbage.
    {
        CsvHandler h;
        CHECK(h.load(write("bad", "Time\tOpen\tHigh\tLow\tClose\tVolume\n"
                                  "2025-01-02 00:00:00\t1\t2\t0.5\t1.5\t100\n"
                                  "2025-xx-03 00:00:00\t1\t2\t0.5\t1.5\t100\n"
                                  "2025-01-04 00:00:00\t1\t2\n"
                                  "2025-01-05 00:00:00\t1\tabc\t0.5\t1.5\t100\r\n")));
        CHECK(h.Chart.size() == 1);
    }
    // #11: loading a second file replaces the first instead of merging.
    {
        CsvHandler h;
        h.load(write("a", "2025-01-02 00:00:00\t1\t2\t0.5\t1.5\t100\n"));
        h.load(write("b", "2026-06-01 00:00:00\t9\t9\t9\t9\t9\n2026-06-02 00:00:00\t9\t9\t9\t9\t9\n"));
        CHECK(h.Chart.size() == 2);
        CHECK(h.Chart.count(Time{2025, 1, 2, 0, 0, 0}) == 0);
    }
    // A missing file fails cleanly and keeps the previous data.
    {
        CsvHandler h;
        h.load(write("keep", "2025-01-02 00:00:00\t1\t2\t0.5\t1.5\t100\n"));
        CHECK(!h.load("/tmp/redchart_does_not_exist.csv"));
        CHECK(h.Chart.size() == 1);
    }
    if (fails) { std::fprintf(stderr, "%d check(s) failed\n", fails); return 1; }
    std::puts("all handler tests passed");
    return 0;
}

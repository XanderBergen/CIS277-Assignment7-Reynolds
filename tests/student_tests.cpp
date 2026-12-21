#include "CampusSort.h"

#include <cstddef>
#include <iostream>
#include <iomanip>
#include <limits>

using Rooms = std::vector<RoomRecord>;

namespace
{
    // Print complete records in a format that can be copied into the README.
    void printRooms(const Rooms& rooms)
    {
        if (rooms.empty())
        {
            std::cout << "Empty vector\n";
            return;
        }

        for (std::size_t i = 0; i < rooms.size(); ++i)
        {
            if (i > 0)
                std::cout << ", ";
            std::cout << '(' << rooms[i].id << ", "
                << std::quoted(rooms[i].location) << ')';
        }
        std::cout << '\n';
    }

    bool check(const char* label, Rooms input, const Rooms& expected)
    {
        std::cout << "\nTest: " << label << '\n';
        std::cout << "Input:    ";
        printRooms(input);

        sortRooms(input);

        std::cout << "Expected: ";
        printRooms(expected);
        std::cout << "Actual:   ";
        printRooms(input);
        std::cout.flush();

        if (input.size() != expected.size())
        {
            std::cerr << "FAIL: " << label << " (expected " << expected.size()
                << " records, got " << input.size() << ")\n";
            return false;
        }

        // Verify the ID and the complete location string at every index.
        for (std::size_t i = 0; i < expected.size(); ++i)
        {
            if (input[i].id != expected[i].id ||
                input[i].location != expected[i].location)
            {
                std::cerr << "FAIL: " << label << " at index " << i
                    << ": expected (" << expected[i].id << ", \""
                    << expected[i].location << "\"), got ("
                    << input[i].id << ", \"" << input[i].location
                    << "\")\n";
                return false;
            }
        }

        std::cout << "PASS: " << label << '\n';
        return true;
    }
}

int main()
{
    int failed = 0;

    const Rooms sample = {
        { 24, "Computer Lab" },{ 31, "Library" },{ 17, "Tutoring" },
        { 10, "Library" },{ 11, "Cafeteria" }
    };
    const Rooms sorted = {
        { 11, "Cafeteria" },{ 24, "Computer Lab" },{ 10, "Library" },
        { 31, "Library" },{ 17, "Tutoring" }
    };

    failed += !check("Five-record example", sample, sorted);
    failed += !check("Empty vector", {}, {});
    failed += !check("One room", { { 42, "Admissions" } }, { { 42, "Admissions" } });
    failed += !check("Already sorted", sorted, sorted);
    failed += !check("Reverse sorted", Rooms(sorted.rbegin(), sorted.rend()), sorted);

    failed += !check("Empty name and ID zero",
        { { 8, "Gym" },{ 0, "" },{ 3, "Gym" },{ 5, "" } },
        { { 0, "" },{ 5, "" },{ 3, "Gym" },{ 8, "Gym" } });

    const unsigned maxId = std::numeric_limits<unsigned>::max();
    failed += !check("Numeric tie-breaking",
        { { maxId, "Library" },{ 10, "Library" },{ 2, "Library" },
         { 0, "Library" } },
        { { 0, "Library" },{ 2, "Library" },{ 10, "Library" },
         { maxId, "Library" } });

    failed += !check("Capitalization, spaces and prefixes",
        { { 4, "lab" },{ 2, "Lab " },{ 7, "Lab" },
         { 9, " Lab" },{ 6, "LAB" },{ 1, "Labs" } },
        { { 9, " Lab" },{ 6, "LAB" },{ 7, "Lab" },
         { 2, "Lab " },{ 1, "Labs" },{ 4, "lab" } });

    std::cout << "\nStudent tests: " << 8 - failed << "/8 passed.\n";
    return failed == 0 ? 0 : 1;
}

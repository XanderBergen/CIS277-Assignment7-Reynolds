#include "CampusSort.h"

#include <iostream>

void printRooms(const char* heading, const std::vector<RoomRecord>& rooms)
{
    std::cout << heading << '\n';
    for (const auto& room : rooms)
        std::cout << room.id << "\t" << room.location << '\n';
}

int main()
{
    std::vector<RoomRecord> rooms = {
        {24, "Computer Lab"},
        {31, "Library"},
        {17, "Tutoring"},
        {10, "Library"},
        {11, "Cafeteria"}
    };

    std::cout << "Campus Room Directory\n\n";
    printRooms("Before sorting:", rooms);
    sortRooms(rooms);
    std::cout << '\n';
    printRooms("After sorting:", rooms);
    return 0;
}

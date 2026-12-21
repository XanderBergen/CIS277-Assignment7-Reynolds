#include "CampusSort.h"

#include <cstddef>

namespace
{
    // Compare the complete keys: location first, then numeric room ID.
    bool comesBefore(const RoomRecord& first, const RoomRecord& second)
    {
        if (first.location != second.location)
            return first.location < second.location;
        return first.id < second.id;
    }

    // Sort the half-open range [first, last).
    void mergeRange(std::vector<RoomRecord>& rooms,
                    std::vector<RoomRecord>& buffer,
                    std::size_t first, std::size_t last)
    {
        if (last - first < 2)
            return;

        const std::size_t mid = first + (last - first) / 2;
        mergeRange(rooms, buffer, first, mid);
        mergeRange(rooms, buffer, mid, last);

        std::size_t left = first;
        std::size_t right = mid;
        std::size_t out = first;

        while (left < mid && right < last)
        {
            // Take the left record on equality to preserve stability.
            if (comesBefore(rooms[right], rooms[left]))
                buffer[out++] = rooms[right++];
            else
                buffer[out++] = rooms[left++];
        }

        // One run is exhausted; copy every record left in the other run.
        while (left < mid)
            buffer[out++] = rooms[left++];
        while (right < last)
            buffer[out++] = rooms[right++];

        for (std::size_t i = first; i < last; ++i)
            rooms[i] = buffer[i];
    }
}

void sortRooms(std::vector<RoomRecord>& rooms)
{
    if (rooms.size() < 2)
        return;

    std::vector<RoomRecord> buffer(rooms.size());
    mergeRange(rooms, buffer, 0, rooms.size());
}

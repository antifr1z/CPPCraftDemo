#include "stdafx.h"
#include "FileIO.h"

#include <fstream>
#include <sstream>
#include <random>
#include <numeric>
#include <algorithm>

QBRecordCollection FileIO::populateDummyData(const std::string& prefix, unsigned numRecords)
{
    QBRecordCollection data;
    data.reserve(numRecords);

    std::ofstream outFile("1000lines.txt");
    outFile << "id,name,value,description\n";

    // Generate shuffled IDs
    std::vector<uint32_t> ids(numRecords);
    std::iota(ids.begin(), ids.end(), 0);

    std::shuffle(ids.begin(), ids.end(), std::mt19937{ std::random_device{}() });

    for (unsigned i = 0; i < numRecords; i++)
    {
        QBRecord rec(
            ids[i],
            prefix + std::to_string(i),
            ids[i] % 100,
            std::to_string(i) + prefix
        );

        // write CSV line
        outFile << ids[i] << ","
            << rec.getName() << ","
            << rec.getValue() << ","
            << rec.getDescription() << "\n";

        data.emplace_back(std::move(rec));
    }

    return data;
}

QBRecordCollection FileIO::loadDataFromFile(const std::string& filename)
{
    QBRecordCollection data;

    std::ifstream inFile(filename);
    if (!inFile.is_open())
        return data;

    std::string line;

    // skip header line
    std::getline(inFile, line);

    while (std::getline(inFile, line))
    {
        std::istringstream ss(line);

        std::string idStr, name, valueStr, description;

        if (std::getline(ss, idStr, ',') &&
            std::getline(ss, name, ',') &&
            std::getline(ss, valueStr, ',') &&
            std::getline(ss, description))
        {
            uint32_t id = static_cast<uint32_t>(std::stoul(idStr));
            uint32_t value = static_cast<uint32_t>(std::stoul(valueStr));

            data.emplace_back(id, name, value, description);
        }
    }

    return data;
}
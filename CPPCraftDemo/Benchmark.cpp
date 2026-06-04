#include "stdafx.h"
#include "Benchmark.h"

#include <vector>
#include <string>
#include <stdexcept>
#include <thread>
#include <omp.h>

static SearchColumn parseColumnName(const std::string& columnName)
{
    if (columnName == "id") return SearchColumn::Id;
    if (columnName == "name") return SearchColumn::Name;
    if (columnName == "value") return SearchColumn::Value;
    if (columnName == "description") return SearchColumn::Description;

    throw std::invalid_argument("Invalid column name: " + columnName);
}

QBRecordIndexList Benchmark::QBFindMatchingRecords(
    const QBRecordCollection& records,
    const std::string& columnName,
    const std::string& matchString)
{
    QBRecordIndexList result;
    result.reserve(records.size());

    SearchColumn col = parseColumnName(columnName);

    uint32_t searchedId = 0;
    uint32_t searchedValue = 0;

    if (col == SearchColumn::Id)
        searchedId = std::stoul(matchString);
    else if (col == SearchColumn::Value)
        searchedValue = std::stoul(matchString);

    for (size_t i = 0; i < records.size(); ++i)
    {
        const QBRecord& rec = records[i];

        bool isMatch = false;

        switch (col)
        {
        case SearchColumn::Id:
            isMatch = (rec.getId() == searchedId);
            break;
        case SearchColumn::Name:
            isMatch = (rec.getName().find(matchString) != std::string::npos);
            break;
        case SearchColumn::Value:
            isMatch = (rec.getValue() == searchedValue);
            break;
        case SearchColumn::Description:
            isMatch = (rec.getDescription().find(matchString) != std::string::npos);
            break;
        }

        if (isMatch)
            result.emplace_back(i);
    }

    return result;
}

QBRecordIndexList Benchmark::QBFindMatchingRecordsParallel(
    const QBRecordCollection& records,
    const std::string& columnName,
    const std::string& matchString)
{
    QBRecordIndexList result;
    result.reserve(records.size());

    int maxThreads = omp_get_max_threads();
    std::vector<QBRecordIndexList> threadResults(maxThreads);

    for (auto& v : threadResults)
        v.reserve(records.size() / maxThreads + 1);

    SearchColumn col = parseColumnName(columnName);

    uint32_t searchedId = 0;
    uint32_t searchedValue = 0;

    if (col == SearchColumn::Id)
        searchedId = std::stoul(matchString);
    else if (col == SearchColumn::Value)
        searchedValue = std::stoul(matchString);

#pragma omp parallel for
    for (int i = 0; i < (int)records.size(); ++i)
    {
        const QBRecord& rec = records[i];

        bool isMatch = false;

        switch (col)
        {
        case SearchColumn::Id:
            isMatch = (rec.getId() == searchedId);
            break;
        case SearchColumn::Name:
            isMatch = (rec.getName().find(matchString) != std::string::npos);
            break;
        case SearchColumn::Value:
            isMatch = (rec.getValue() == searchedValue);
            break;
        case SearchColumn::Description:
            isMatch = (rec.getDescription().find(matchString) != std::string::npos);
            break;
        }

        if (isMatch)
        {
            int tid = omp_get_thread_num();
            threadResults[tid].push_back(i);
        }
    }

    for (auto& t : threadResults)
        result.insert(result.end(), t.begin(), t.end());

    return result;
}

QBRecordIndexList Benchmark::QBFindMatchingRecordsParallelThreads(
    const QBRecordCollection& records,
    const std::string& columnName,
    const std::string& matchString)
{
    QBRecordIndexList result;
    result.reserve(records.size());

    size_t numThreads = std::max(1u, std::thread::hardware_concurrency());

    std::vector<QBRecordIndexList> threadResults(numThreads);

    for (auto& v : threadResults)
        v.reserve(records.size() / numThreads + 1);

    SearchColumn col = parseColumnName(columnName);

    uint32_t searchedId = 0;
    uint32_t searchedValue = 0;

    if (col == SearchColumn::Id)
        searchedId = std::stoul(matchString);
    else if (col == SearchColumn::Value)
        searchedValue = std::stoul(matchString);

    size_t chunk = (records.size() + numThreads - 1) / numThreads;

    std::vector<std::thread> threads;

    auto worker = [&](size_t tid)
        {
            size_t start = tid * chunk;
            size_t end = std::min(start + chunk, records.size());

            for (size_t i = start; i < end; ++i)
            {
                const QBRecord& rec = records[i];

                bool isMatch = false;

                switch (col)
                {
                case SearchColumn::Id:
                    isMatch = (rec.getId() == searchedId);
                    break;
                case SearchColumn::Name:
                    isMatch = (rec.getName().find(matchString) != std::string::npos);
                    break;
                case SearchColumn::Value:
                    isMatch = (rec.getValue() == searchedValue);
                    break;
                case SearchColumn::Description:
                    isMatch = (rec.getDescription().find(matchString) != std::string::npos);
                    break;
                }

                if (isMatch)
                    threadResults[tid].push_back(i);
            }
        };

    for (size_t i = 0; i < numThreads; ++i)
        threads.emplace_back(worker, i);

    for (auto& t : threads)
        t.join();

    for (auto& t : threadResults)
        result.insert(result.end(), t.begin(), t.end());

    return result;
}
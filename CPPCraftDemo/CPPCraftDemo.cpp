#include "stdafx.h"
#include <string>
#include <vector>
#include <algorithm>
#include <assert.h>
#include <chrono>
#include <iostream>
#include <ratio>
#include <random>
#include <numeric>
#include <sstream>
#include <fstream>
#include <direct.h>
#include <omp.h>
#include <thread>

#include "QBRecord.h"
#include "RecordDataBase.h"
#include "FileIO.h"
#include "Benchmark.h"

using QBRecordCollection = std::vector<QBRecord>;
using QBRecordCollectionPtr = std::vector<const QBRecord*>;


void testRecordSearch(const QBRecordCollection& records, const std::string& column, const std::string& searchItem, const std::string& label) {
	auto startTimer = std::chrono::high_resolution_clock::now();
	auto searchResults = Benchmark::QBFindMatchingRecords(records, column, searchItem);
    auto endTimer = std::chrono::high_resolution_clock::now();

    double ms = std::chrono::duration<double, std::milli>(endTimer - startTimer).count();
	std::cout << "QBFindMatchingRecords" << std::endl;
    std::cout << label << ": " << ms << "ms (found " << searchResults.size() << " records)" << std::endl;

	startTimer = std::chrono::high_resolution_clock::now();
	searchResults = Benchmark::QBFindMatchingRecordsParallel(records, column, searchItem);
	endTimer = std::chrono::high_resolution_clock::now();

	ms = std::chrono::duration<double, std::milli>(endTimer - startTimer).count();
	std::cout << "QBFindMatchingRecordsParallel" << std::endl;
	std::cout << label << ": " << ms << "ms (found " << searchResults.size() << " records)" << std::endl;

	startTimer = std::chrono::high_resolution_clock::now();
	searchResults = Benchmark::QBFindMatchingRecordsParallelThreads(records, column, searchItem);
	endTimer = std::chrono::high_resolution_clock::now();

	ms = std::chrono::duration<double, std::milli>(endTimer - startTimer).count();
	std::cout << "QBFindMatchingRecordsParallelThreads" << std::endl;
	std::cout << label << ": " << ms << "ms (found " << searchResults.size() << " records)" << std::endl;
}

void benchmarkDatabase(const QBRecordCollection& records, const std::string& searchName, uint32_t searchId) {
	auto startTimer = std::chrono::high_resolution_clock::now();
	RecordDataBase db(records);
	auto endTimer = std::chrono::high_resolution_clock::now();

	auto buildTimeMs = std::chrono::duration<double, std::milli>(endTimer - startTimer).count();
	std::cout << "RecordDataBase build time: " << buildTimeMs << "ms" << std::endl;

	constexpr size_t numIterations = 1000;

	startTimer = std::chrono::high_resolution_clock::now();
	for (auto i = 0; i < numIterations; ++i) {
		db.getRecordById(searchId);
	}
	endTimer = std::chrono::high_resolution_clock::now();
	auto idSearchTimeMs = std::chrono::duration<double, std::milli>(endTimer - startTimer).count();
	std::cout << "Indexed ID test: " << idSearchTimeMs / numIterations << "ms avg\n";

	
	startTimer = std::chrono::high_resolution_clock::now();
	for (auto i = 0; i < numIterations; ++i) {

		db.getRecordsByName(searchName);
	}
	endTimer = std::chrono::high_resolution_clock::now();
	auto nameSearchTimeMs = std::chrono::duration<double, std::milli>(endTimer - startTimer).count();
	std::cout << "Name ID test: " << nameSearchTimeMs / numIterations << "ms avg\n";

	startTimer = std::chrono::high_resolution_clock::now();
	for (auto i = 0; i < numIterations; ++i) {

		auto valueSearchResults = db.getRecordsByValue(24);
	}
	endTimer = std::chrono::high_resolution_clock::now();
	auto valueSearchTimeMs = std::chrono::duration<double, std::milli>(endTimer - startTimer).count();
	std::cout << "Value ID test: " << valueSearchTimeMs / numIterations << "ms avg\n";

	startTimer = std::chrono::high_resolution_clock::now();
	for (auto i = 0; i < numIterations; ++i) {

		db.getRecordsByDescription("500testdata");
	}
	endTimer = std::chrono::high_resolution_clock::now();
	auto descSearchTimeMs = std::chrono::duration<double, std::milli>(endTimer - startTimer).count();
	std::cout << "Desc ID test: " << descSearchTimeMs / numIterations << "ms avg\n";


	startTimer = std::chrono::high_resolution_clock::now();
	for (auto i = 0; i < numIterations; ++i) {

		auto deleteResults = db.deleteRecordById(searchId);
	}
	endTimer = std::chrono::high_resolution_clock::now();
	auto deleteResultsTimeMs = std::chrono::duration<double, std::milli>(endTimer - startTimer).count();
	std::cout << "Delete ID test: " << deleteResultsTimeMs / numIterations << "ms avg\n";

	//just a check for the delete
	auto recordAfterDelete = db.getRecordById(searchId);
	std::cout << "Record with id " << searchId << " after delete: " << (recordAfterDelete ? "found" : "not found") << std::endl;
}

void runPerformanceTests(const QBRecordCollection& records) {

	std::cout << "=== Running Performance Tests ===" << std::endl;

	testRecordSearch(records, "name", "testdata500", "Search by name");
	testRecordSearch(records, "value", "24", "Search by value");
	testRecordSearch(records, "id", "500", "Search by id");
	testRecordSearch(records, "description", "500testdata", "Search by description");
	benchmarkDatabase(records, "testdata500", 500);
}

extern void runUnitTests();

int main(int argc, _TCHAR* argv[])
{
	auto testData1 = FileIO::loadDataFromFile("../testRecordsFolder/1000lines.txt");
	//std::cout << "Loaded testData1: " << testData1.size() << " records" << std::endl;
	runPerformanceTests(testData1);

	auto testData2 = FileIO::loadDataFromFile("../testRecordsFolder/10000lines.txt");
	//std::cout << "Loaded testData2: " << testData2.size() << " records" << std::endl;
	runPerformanceTests(testData2);

	auto testData3 = FileIO::loadDataFromFile("../testRecordsFolder/100000lines.txt");
	//std::cout << "Loaded testData3: " << testData3.size() << " records" << std::endl;
	runPerformanceTests(testData3);

	runUnitTests();

    using namespace std::chrono;
    // populate a bunch of data
    //auto data = populateDummyData("testdata", 1000);

    // Find a record that contains and measure the perf
    auto startTimer = steady_clock::now();
    auto filteredSet = Benchmark::QBFindMatchingRecords(testData1, "name", "testdata500");
    auto filteredSet2 = Benchmark::QBFindMatchingRecords(testData1, "value", "24");
    std::cout << "profiler: " << double((steady_clock::now() - startTimer).count()) * steady_clock::period::num / steady_clock::period::den << std::endl;

    // make sure that the function is correct
    assert(filteredSet.size() == 1);
	return 0;
}


#include "stdafx.h"
#include "QBRecord.h"
#include "Benchmark.h"

#include <cassert>
#include <vector>
#include <iostream>

void runUnitTests() {
	std::cout << "=== Running Unit Tests ===" << std::endl;

	QBRecordCollection records;
	records.emplace_back(1, "testdata1", 10, "description1");
	records.emplace_back(2, "testdata2", 20, "description2");
	records.emplace_back(3, "testdata3", 30, "description3");

	// Test 1
	auto results = Benchmark::QBFindMatchingRecords(records, "name", "testdata2");
	assert(results.size() == 1);
	assert(records[results[0]].getId() == 2);

	std::cout << "✓ Test 1 passed" << std::endl;

	// Test 2
	results = Benchmark::QBFindMatchingRecords(records, "value", "30");
	assert(results.size() == 1);
	assert(records[results[0]].getId() == 3);

	std::cout << "✓ Test 2 passed" << std::endl;

	// Test 3
	results = Benchmark::QBFindMatchingRecords(records, "id", "1");
	assert(results.size() == 1);
	assert(records[results[0]].getName() == "testdata1");

	std::cout << "✓ Test 3 passed" << std::endl;

	// Test 4
	results = Benchmark::QBFindMatchingRecords(records, "description", "description2");
	assert(results.size() == 1);
	assert(records[results[0]].getId() == 2);

	std::cout << "✓ Test 4 passed" << std::endl;

	// Test 5
	results = Benchmark::QBFindMatchingRecords(records, "name", "nonexistent");
	assert(results.empty());

	std::cout << "✓ Test 5 passed" << std::endl;

	std::cout << "=== ALL TESTS PASSED ===" << std::endl;
}
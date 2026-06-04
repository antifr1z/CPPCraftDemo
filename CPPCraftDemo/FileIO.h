#pragma once

#include <fstream>
#include <sstream>
#include <string>
#include <chrono>
#include <vector>
#include <algorithm>
#include <numeric>
#include <random>

#include "QBRecord.h"
#include "RecordDataBase.h"

class FileIO {
public:
	static QBRecordCollection populateDummyData(const std::string& prefix, unsigned numRecords);
	static QBRecordCollection loadDataFromFile(const std::string& filename);
};
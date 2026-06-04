#pragma once

#include "QBRecord.h"
#include "RecordDataBase.h"

enum class SearchColumn {
	Id,
	Name,
	Value,
	Description
};

class Benchmark {
public:
	static QBRecordIndexList QBFindMatchingRecords(const QBRecordCollection& records, const std::string& columnName, const std::string& matchString);
	static QBRecordIndexList QBFindMatchingRecordsParallel(const QBRecordCollection& records, const std::string& columnName, const std::string& matchString);
	static QBRecordIndexList QBFindMatchingRecordsParallelThreads(const QBRecordCollection& records, const std::string& columnName, const std::string& matchString);
};
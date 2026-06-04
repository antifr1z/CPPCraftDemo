#pragma once

#include <vector>
#include <string>
#include <unordered_map>
#include <memory>

#include "QBRecord.h"

using QBRecordCollection = std::vector<QBRecord>;
using QBRecordIndexList = std::vector<size_t>;

class RecordDataBase {
public:
	explicit RecordDataBase(QBRecordCollection recs);

	const QBRecord* getRecordById(uint32_t id) const;
	QBRecordIndexList getRecordsByName(const std::string& name) const;
	QBRecordIndexList getRecordsByValue(uint32_t value) const;
	QBRecordIndexList getRecordsByDescription(const std::string& name) const;

	bool deleteRecordById(uint32_t id);

private:
	void rebuildIndexes();

private:
	QBRecordCollection m_records;

	std::unordered_map<uint32_t, size_t> m_recordIndexMap;
	std::unordered_map<std::string, QBRecordIndexList> m_recordNameMap;
	std::unordered_map<uint32_t, QBRecordIndexList> m_recordValueMap;
	std::unordered_map<std::string, QBRecordIndexList> m_recordDescriptionMap;
};
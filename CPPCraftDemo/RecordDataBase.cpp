#include "stdafx.h"
#include "RecordDataBase.h"

RecordDataBase::RecordDataBase(QBRecordCollection recs)
	: m_records(std::move(recs))
{
	rebuildIndexes();
}

const QBRecord* RecordDataBase::getRecordById(uint32_t id) const {
	auto it = m_recordIndexMap.find(id);
	return (it != m_recordIndexMap.end()) ? &m_records[it->second] : nullptr;
}

QBRecordIndexList RecordDataBase::getRecordsByName(const std::string& name) const {
	auto it = m_recordNameMap.find(name);
	return (it != m_recordNameMap.end()) ? it->second : QBRecordIndexList{};
}

QBRecordIndexList RecordDataBase::getRecordsByValue(uint32_t value) const {
	auto it = m_recordValueMap.find(value);
	return (it != m_recordValueMap.end()) ? it->second : QBRecordIndexList{};
}

QBRecordIndexList RecordDataBase::getRecordsByDescription(const std::string& description) const {
	auto it = m_recordDescriptionMap.find(description);
	return (it != m_recordDescriptionMap.end()) ? it->second : QBRecordIndexList{};
}

bool RecordDataBase::deleteRecordById(uint32_t id) {
	auto it = m_recordIndexMap.find(id);

	if (it == m_recordIndexMap.end()) {
		return false;
	}

	size_t indexToRemove = it->second;
	std::swap(m_records[indexToRemove], m_records.back());
	m_records.pop_back();

	rebuildIndexes();
	return true;
}

void RecordDataBase::rebuildIndexes() {
	m_recordIndexMap.clear();
	m_recordNameMap.clear();
	m_recordValueMap.clear();
	m_recordDescriptionMap.clear();

	for (size_t i = 0; i < m_records.size(); ++i) {
		const QBRecord& rec = m_records[i];

		m_recordIndexMap[rec.getId()] = i;
		m_recordNameMap[rec.getName()].emplace_back(i);
		m_recordValueMap[rec.getValue()].emplace_back(i);
		m_recordDescriptionMap[rec.getDescription()].emplace_back(i);
	}
}
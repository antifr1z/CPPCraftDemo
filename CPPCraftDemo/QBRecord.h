#pragma once
#include <iostream>
#include <vector>
#include <string>

class QBRecord {
public:
	QBRecord(uint32_t id, std::string name, uint32_t value, std::string description) : 
		m_recordId(id), 
		m_recordName(std::move(name)), 
		m_recordValue(value), 
		m_recordDescription(std::move(description))
	{}
	~QBRecord() = default;

	QBRecord(QBRecord&& other) noexcept = default;
	QBRecord& operator=(QBRecord&& other) noexcept = default;

	QBRecord(const QBRecord&) = default;
	QBRecord& operator=(const QBRecord&) = default;

public:
	uint32_t getId() const { return m_recordId; }
	const std::string& getName() const { return m_recordName; }
	uint32_t getValue() const { return m_recordValue; }
	const std::string& getDescription() const { return m_recordDescription; }	

private:
	uint32_t m_recordId;
	std::string m_recordName;
	uint32_t m_recordValue;
	std::string m_recordDescription;
};
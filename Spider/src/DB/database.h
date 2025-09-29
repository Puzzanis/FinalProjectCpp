#pragma once
#include <format>
#include <cassert>
#include <exception>
#include <iostream>
#include <pqxx/pqxx>
#include <mutex>
#include <windows.h>
#include <set>
#include <tuple>

class Database
{
private:
	std::string userName_{};
	std::string pwd_{};
	std::string dbName_{};
	std::string host_{};
	std::string port_{};
	//pqxx::work* tx;
	std::unique_ptr <pqxx::connection> conn;
	std::mutex mtx; // добавляем мьютекс

	static Database* instance;

	Database(const std::string& userName, const std::string& pwd, const std::string& dbName, const std::string& host, const int& port);
	~Database();

public:
	// Delete the copy constructor and assignment operator
	Database(const Database&) = delete;
	Database& operator=(const Database&) = delete;
	static Database& getInstance(const std::string& userName, const std::string& pwd, const std::string& dbName, const std::string& host, const int& port);
	void createTable();
	void deleteTable();
	void CloseConnection();

	void word_add(const std::string newWord);
	void link_add(const std::string newLink);
	std::map < std::string, int> getWordId();
	int getLinkId(const std::string& linkValue);
	void frequency_add(const int linkID, const int wordID, const int frequency);
	std::map<std::string, int> seachRequest(std::string word_to_search);
};
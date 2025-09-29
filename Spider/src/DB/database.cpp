#include "database.h"

Database::Database(const std::string& userName, const std::string& pwd, const std::string& dbName, const std::string& host, const int& port)
{
	userName_ = std::format("user={} ",		userName);
	dbName_   = std::format("dbname ={} ",	dbName);
	host_     = std::format("host={} ",		host);
	port_     = std::format("port={} ",		port);
	pwd_      = std::format("password={} ", pwd);

	try 
	{
		std::unique_ptr<pqxx::connection> c1 = std::make_unique<pqxx::connection>(host_ + port_ + dbName_ + userName_ + pwd_ );
		conn = std::move(c1);
		(*conn).set_client_encoding("UTF8");

		conn->prepare("create_table_links", "CREATE TABLE IF NOT EXISTS links (id SERIAL PRIMARY KEY, link TEXT UNIQUE NOT NULL);");
		conn->prepare("create_table_words", "CREATE TABLE IF NOT EXISTS words (id SERIAL PRIMARY KEY, word VARCHAR(40) UNIQUE NOT NULL);");
		conn->prepare("create_table_frequencies", "CREATE TABLE IF NOT EXISTS frequencies (links_id INTEGER REFERENCES links(id), words_id INTEGER REFERENCES words(id), frequency INTEGER, CONSTRAINT pk PRIMARY KEY(links_id, words_id));");
		conn->prepare("delete_table_frequencies", "DROP TABLE IF EXISTS frequencies;");
		conn->prepare("delete_table_words", "DROP TABLE IF EXISTS words;");
		conn->prepare("delete_table_links", "DROP TABLE IF EXISTS links; ");
}
	catch (const std::exception& ex)
	{
		std::cout << ex.what() << std::endl;
	}
};

Database::~Database()
{
	conn->~connection();
}

void Database::CloseConnection() {
	std::lock_guard<std::mutex> lock(mtx);
	pqxx::work tx{ *conn };
	tx.commit();
}

Database& Database::getInstance(const std::string& userName, const std::string& pwd, const std::string& dbName, const std::string& host, const int& port)
{
	if (!instance) {
		instance = new Database(userName, pwd, dbName, host, port);
	}
	return *instance;
}

void Database::createTable()
{
	try
	{
		pqxx::work tx{ *conn };
		tx.exec_prepared("create_table_links");
		tx.exec_prepared("create_table_words");
		tx.exec_prepared("create_table_frequencies");
		tx.commit();
	}
	catch (const std::exception& ex) {
		std::cout << "\n\t" << __FILE__ << ", line: " << __LINE__;
		std::string except = ex.what();
		std::cout << "\n" << except;
	}
}

void Database::deleteTable()
{
	try
	{
		pqxx::work tx{ *conn };
		tx.exec_prepared("delete_table_frequencies");
		tx.exec_prepared("delete_table_words");
		tx.exec_prepared("delete_table_links");
		tx.commit();
	}
	catch (const std::exception& ex) {
		std::cout << "\n\t" << __FILE__ << ", line: " << __LINE__;
		std::string except = ex.what();
		std::cout << "\n" << except;
	}
	
}

void Database::word_add(const std::string newWord) {
	std::lock_guard<std::mutex> lock(mtx);
	try
	{
		pqxx::work tx{ *conn };
		std::string str_word_add = "INSERT INTO Words (word) VALUES ('" + tx.esc(newWord) + "') ON CONFLICT (word) DO NOTHING;";
		tx.exec(str_word_add);
		tx.commit();
	}
	catch (const std::exception& ex) {
		std::cout << "\n\t" << __FILE__ << ", line: " << __LINE__;
		std::cout << "\nFail to add new word: " << newWord;
		std::string except = ex.what();
		std::cout << "\n" << except;
	}
}

void Database::link_add(const std::string newLink)
{
	std::lock_guard<std::mutex> lock(mtx);
	try
	{
		pqxx::work tx{ *conn };
		std::string str_link_add = "INSERT INTO Links (link) VALUES ('" + tx.esc(newLink) + "') ON CONFLICT (link) DO NOTHING;";
		tx.exec(str_link_add);
		tx.commit();
	}
	catch (const std::exception& ex) {
		std::cout << "\n\t" << __FILE__ << ", line: " << __LINE__;
		std::cout << "\nFail to add new link: " << newLink;
		std::string except = ex.what();
		std::cout << "\n" << except;
	}
}

std::map<std::string, int> Database::getWordId()
{
	std::lock_guard<std::mutex> lock(mtx);
	std::map<std::string, int> wordIdMap;
	try
	{
		pqxx::work tx{ *conn };
		std::string select_word_id_pair = ("SELECT id, word FROM Words");
		pqxx::result result = tx.exec(select_word_id_pair);
		for (size_t row = 0; row < result.size(); ++row) {
			int id = result[row].at("id").as<int>();
			std::string word = result[row].at("word").as<std::string>();
			wordIdMap[word] = id;
		}
		return wordIdMap;
	}
	catch (const std::exception& ex) {
		std::cout << "\n\t" << __FILE__ << ", line: " << __LINE__;
		std::cout << "\nFail to get all words ID: ";
		std::string except = ex.what();
		std::cout << "\n" << except;
	}
}

int Database::getLinkId(const std::string& linkValue)
{
	std::lock_guard<std::mutex> lock(mtx);
	try
	{
		pqxx::work tx{ *conn };
		std::string select_link_id = "SELECT id FROM Links WHERE link = '" + tx.esc(linkValue) + "'";
		pqxx::result result = tx.exec(select_link_id);
		int id = result[0][0].as<int>();
		if (!result.empty()) {
			int id = result[0][0].as<int>();
			return id;
		}
		else {
			// Если результат пустой, вернуть -1 или другое значение по умолчанию
			return -1;
		}
	}
	catch (const std::exception& ex) {
		std::cout << "\n\t" << __FILE__ << ", line: " << __LINE__;
		std::cout << "\nFail to get link ID: " << linkValue;
		std::string except = ex.what();
		std::cout << "\n" << except;
		return -1;
	}
}

void Database::frequency_add(const int linkID, const int wordID, const int frequency)
{
	std::lock_guard<std::mutex> lock(mtx);
	try
	{
		pqxx::work tx{ *conn };
		std::string insert_frequency = "INSERT INTO frequencies (links_id, words_id, frequency) VALUES ("
			+ tx.quote(linkID) + ", "
			+ tx.quote(wordID) + ", "
			+ tx.quote(frequency) + ") ON CONFLICT (links_id, words_id) DO NOTHING;";
		tx.exec(insert_frequency);
		tx.commit();
	}
	catch (const std::exception& ex) {
		std::cout << "\n\t" << __FILE__ << ", line: " << __LINE__;
		std::cout << "\nFail to frequency_add: " << linkID << ": " << wordID << ": " << frequency;
		std::string except = ex.what();
		std::cout << "\n" << except;
	}
}

std::map<std::string, int> Database::seachRequest(std::string word_to_search) {
	std::lock_guard<std::mutex> lock(mtx);
	std::map<std::string, int> linksAndFrequency;
	
	try
	{
		pqxx::work tx{ *conn };
		std::string search_request = "SELECT links.link, frequencies.frequency FROM links "
			"JOIN frequencies ON links.id = frequencies.links_id "
			"JOIN words ON words.id = frequencies.words_id "
			"WHERE words.word = " + tx.quote(word_to_search) +
			" ORDER BY frequencies.frequency DESC LIMIT 100;";
		pqxx::result result_set = tx.exec(search_request);
		for (const pqxx::row& row : result_set) {
			std::string link = row[0].as<std::string>();
			int frequency = row[1].as<int>();
			linksAndFrequency[link] = frequency;
		}
	}
	catch (const std::exception& ex) {
		std::cout << "\n\t" << __FILE__ << ", line: " << __LINE__;
		std::cout << "\nFail to word seach " << word_to_search;
		std::string except = ex.what();
		std::cout << "\n" << except;
	}
	return linksAndFrequency;
}

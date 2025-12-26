#include "../thirdparty/httplib.h"
#include <mutex>
#include <string>
#include <fstream>

std::string str_text; // text content
std::mutex g_mutex; // global mutex

int progress_1 = -1; // player I progress
int progress_2 = -1; // player II progress

void on_login(const httplib::Request& req, httplib::Response& res);
void on_query_text(const httplib::Request& req, httplib::Response& res);
void on_update_1(const httplib::Request& req, httplib::Response& res);
void on_update_2(const httplib::Request& req, httplib::Response& res);

int main(int argc, char** argv) {
	std::ifstream file("text.txt");
	if (!file.good()) {
		MessageBox(nullptr, L"Unable to open file text.txt", L"Launch failed", MB_OK | MB_ICONERROR);
		return -1;
	}
	
	std::stringstream str_stream;
	str_stream << file.rdbuf();
	str_text = str_stream.str();

	file.close();

	httplib::Server server;
	server.Post("/login", on_login);
	server.Post("/query_text", on_query_text);
	server.Post("/update_1", on_update_1);
	server.Post("/update_2", on_update_2);

	server.listen("localhost", 25565);
	return 0;
}

void on_login(const httplib::Request& req, httplib::Response& res) {
	std::lock_guard<std::mutex> lock(g_mutex);
	// NOTE: if player I && II is already in game then return -1
	// else return the ID of the logined player
	if (progress_1 >= 0 && progress_2 >= 0) {
		res.set_content("-1", "text/plain");
		return;
	}

	bool player_1_in_game = progress_1 >= 0;

	res.set_content(player_1_in_game ? "2" : "1", "text/plain");
	player_1_in_game ? (progress_2 = 0) : (progress_1 = 0);
}

void on_query_text(const httplib::Request& req, httplib::Response& res) {
	res.set_content(str_text, "text/plain");
}

void on_update_1(const httplib::Request& req, httplib::Response& res) {
	std::lock_guard<std::mutex> lock(g_mutex);

	// NOTE: 更新玩家1的进度,读取玩家2的进度
	progress_1 = std::stoi(req.body);

	res.set_content(std::to_string(progress_2), "text/plain");
}

void on_update_2(const httplib::Request& req, httplib::Response& res) {
	std::lock_guard<std::mutex> lock(g_mutex);

	progress_2 = std::stoi(req.body);

	res.set_content(std::to_string(progress_1), "text/plain");
}

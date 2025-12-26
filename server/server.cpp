#include "../thirdparty/httplib.h"

std::string g_str;
std::mutex g_mutex;

void on_hello(const httplib::Request& req, httplib::Response& res);

int main(int argc, char** argv) {
	httplib::Server server;
	server.Post("/hello", on_hello);

	server.listen("localhost", 25565);
	return 0;
}
void on_hello(const httplib::Request& req, httplib::Response& res) {
	// NOTE: 人为进行开关锁可能造成遗漏从而导致死锁,可以选用RAII方法, stl里提供了lock_guard
	//g_mutex.lock();
	// NOTE: lock guard构造时自动进行上锁,离开作用域时析构方法自动进行解锁
	std::lock_guard<std::mutex> lock(g_mutex);

	g_str = req.body;

	std::cout << "Hello from Client!" << std::endl;
	res.set_content("Hello from Server!", "text/plain");

	//g_mutex.unlock();
}

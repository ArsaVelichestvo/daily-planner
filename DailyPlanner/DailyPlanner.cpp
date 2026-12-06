#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Task {
	string title;
	string time;
	bool isDone = false;
};

int main() {
	setlocale(LC_ALL, "Russian");

	vector<Task> tasks;
	cout << "Планировщик дня успешно запущен!" << endl;
	return 0;
}
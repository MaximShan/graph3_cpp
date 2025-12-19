#include <iostream>
#include <fstream>
#include <windows.h>

using namespace std;

bool depth_first_search(int v, int parent, int graph[100][100], bool visited[100], int N);

int main() {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	ifstream fin("input.txt");
	//ifstream fin("input2.txt");
	int graph[100][100];
	bool visited[100] = { false };
	int N;
	fin >> N;

	for (int i = 0; i < N; i++)
		for (int j = 0; j < N; j++)
			fin >> graph[i][j];

	bool Cycle = false;

	for (int i = 0; i < N; i++) {
		if (!visited[i]) {
			if (depth_first_search(i, -1, graph, visited, N)) {
				Cycle = true;
				break;
			}
		}
	}

	if (Cycle)
		cout << "В графе есть цикл" << endl;
	else
		cout << "В графе нет цикла" << endl;

	return 0;
}

bool depth_first_search(int v, int parent, int graph[100][100], bool visited[100], int N) {
	visited[v] = true;
	for (int i = 0; i < N; i++) {
		if (graph[v][i] == 1) {
			if (!visited[i]) {
				if (depth_first_search(i, v, graph, visited, N))
					return true;
			}
			else if (i != parent) {
				return true;
			}
		}
	}
	return false;
}
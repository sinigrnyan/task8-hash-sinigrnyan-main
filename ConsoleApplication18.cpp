#include <iostream>
#include <string>
#include <fstream>

using namespace std;

int main(int argc, char* argv[]) {
	if (argc < 3) {
		return 1;
	}
	std::ifstream inFile(argv[1]);
	if (!inFile) {
		return 2;
	}
	std::ofstream outFile(argv[2]);
	if (!outFile) {
		return 3;
	}
    int c[100000];
	int a, i = 0, j = 0, s, l=0, z=0;
	string b;
	inFile >> a;
	inFile.ignore();
	while (i != a)
	{
		getline(inFile, b);
		if ((b[0]) == '+')
		{
			b = b.substr(2);
			s = stoi(b);
			c[i] = s;
			if (s == 0)
			{
				l++;
			}

		}
		if ((b[0]) == '-')
		{
			b = b.substr(2);
			s = stoi(b);
			while (j != i)
			{
				if (c[j] == s)
				{
					c[j] = 0;
				}
				j++;
			}
			j = 0;
			if (s == 0)
			{
				l--;
			}
		}
		if ((b[0]) == '?')
		{
			b = b.substr(2);
			s = stoi(b);
			while (j != i)
			{
				if (c[j] == s)
				{
					z = 1;
				}
				j++;
			}
			j = 0;
				if ((z == 1) and (s != 0))
				{
					outFile << "true" << endl;
				}
				if ((z == 1) and (s ==0) and (l!=0))
				{
					outFile << "true" << endl;
				}
				if ((z != 1) or ((s == 0) and (l == 0)))
				{
					outFile << "false" << endl;
				}
				z = 0;
		}
		i++;
	}
	inFile.close();
	outFile.close();
	return 0;
}

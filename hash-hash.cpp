#include <iostream>
#include <fstream>

using namespace std;

const int T_S = 1000000;
class HashTableEntry 
{
public:
    int k;
    int v;
    HashTableEntry(int k, int v) 
    {
        this->k = k;
        this->v = v;
    }
};
class HashMapTable 
{
private:
    HashTableEntry** t;
public:
    HashMapTable() 
    {
        t = new HashTableEntry * [T_S];
        for (int i = 0; i < T_S; i++) 
        {
            t[i] = NULL;
        }
    }
    int HashFunc(int k) 
    {
        return k % T_S;
    }
    void Insert(int k, int v) 
    {
        int h = HashFunc(k);
        while (t[h] != NULL && t[h]->k != k) 
        {
            h = HashFunc(h + 1);
        }
        if (t[h] != NULL)
            delete t[h];
        t[h] = new HashTableEntry(k, v);
    }
    int SearchKey(int k) 
    {
        int h = HashFunc(k);
        while (t[h] != NULL && t[h]->k != k) 
        {
            h = HashFunc(h + 1);
        }
        if (t[h] == NULL)
            return -1;
        else
            return t[h]->v;
    }
    void Remove(int k) {
        int h = HashFunc(k);
        while (t[h] != NULL) 
        {
            if (t[h]->k == k)
                break;
            h = HashFunc(h + 1);
        }
        if (t[h] == NULL) 
        {
            return;
        }
        else 
        {
            delete t[h];
        }
    }
};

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
	HashMapTable hash;
	int a, i = 0, j = 0, s, l = 0, z = 0;
	char b;
	inFile >> a;
	while (i != a)
	{
		inFile >> b;
		if ((b) == '+')
		{
			inFile >> s;
			hash.Insert(s, s);
		}
		if ((b) == '-')
		{
			inFile >> s;
			hash.Remove(s);
		}
		if ((b) == '?')
		{
            inFile >> s;
            if (hash.SearchKey(s) == -1)
            {
                outFile << "false" << endl;
            }
            else 
            {
                outFile << "true" << endl;
            }
		}
		i++;
	}
	inFile.close();
	outFile.close();
	return 0;
}
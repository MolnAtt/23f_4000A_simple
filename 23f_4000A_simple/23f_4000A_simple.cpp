#include <iostream>
#include <vector>
#include <unordered_map> // azonnali elérés, de kicsit több helyet foglal, mint a map, és rendetlenül vannak benne az elemek.

using namespace std;

class Fa
{
public:
	int sorszam; // ezt most mi találjuk ki, mert ezzel könnyebb lesz kezelni a gráfot.
	string id;
	int magassag;
	string tipus;

	Fa(int sorszam, string id, int magassag, string tipus)
	{
		this->sorszam = sorszam;
		this->id = id;
		this->magassag = magassag;
		this->tipus = tipus;
	}

	Fa()
	{
		this->sorszam = - 1;
		this->id = "nincs";
		this->magassag = -1;
		this->tipus = "nincs";
	}

	~Fa()
	{
		//cout << "A fa objektum destruktora lefutott." << endl;
	}

private:

};


unordered_map<string, Fa> fa_index;

vector<Fa> beolvas_fak() {
	cout << "Add meg 102 fa adatait!" << endl;
	cout << "(Az elso sor tartalmazza a mezoneveket is!)" << endl;

	string h1, h2, h3;
	cin >> h1 >> h2 >> h3; // fejléc átugrása (3 oszlop)

	vector<Fa> fak;
	for (int i = 0; i < 102; i++) {
		string id;
		int magassag;
		string tipus;
		cin >> id >> magassag >> tipus;
		Fa fa(i, id, magassag, tipus);
		fa_index[id] = fa; // indexelés azonnali eléréshez
		fak.push_back(fa);
	}
	cout << "Fak beolvasva:" << fak.size() << " db." << endl;
	return fak;
}


/// <summary>
/// A beolvasás egy párt ad vissza, amelynek elsõ eleme egy gráf teljes leírása, a második pedig a fák táblázata
/// </summary>
/// <returns></returns>
vector<vector<int>> beolvas_kotelek(const vector<Fa> &fak) {
	vector<vector<int>> graf(fak.size(), vector<int>()); // létrehozunk annyi üres számvektort, amennyi fa van.


	cout << "Add meg a graf 212 kotelet!" << endl;
	cout << "(Az elso sor tartalmazza a mezoneveket is!)" << endl;

	string nemkell;
	cin >> nemkell >> nemkell; // fejlécet átugorjuk

	cout << "fak beolvasasa";
	for (int i = 0; i < 212; i++) {
		string honnan_id;
		string hova_id;
		//cout << "add meg hogy honnan hova megy (id alapjan)\n";
		cin >> honnan_id >> hova_id;

		Fa honnan = fa_index[honnan_id];
		Fa hova = fa_index[hova_id];

		if (honnan.magassag > hova.magassag)
		{
			graf[honnan.sorszam].push_back(hova.sorszam); 
		}
		else if (honnan.magassag < hova.magassag)
		{
			graf[hova.sorszam].push_back(honnan.sorszam);
		}
	}

	return graf;
}

void to_graphviz(vector<vector<int>> graf, vector<Fa> fak) {
	for (int sorszam_honnan = 0; sorszam_honnan < graf.size(); sorszam_honnan++)
	{
		for (auto& sorszam_hova : graf[sorszam_honnan])
		{
			cout << fak[sorszam_honnan].id << " -> " << fak[sorszam_hova].id << "; \n";
		}
	}
}

bool elerheto_e(string id1, string id2, vector<vector<int>> graf, vector<Fa> fak) {
	Fa honnan = fa_index[id1];
	Fa hova = fa_index[id2];

	for (auto& hova_sorszam : graf[honnan.sorszam])
	{
		if (hova_sorszam == hova.sorszam)
		{
			return true;
		}
	}

	return false;
}


int main()
{
	vector<Fa> fak = beolvas_fak();
	vector<vector<int>> graf = beolvas_kotelek(fak);

	to_graphviz(graf, fak);

	cout << "Elerheto-e a 601-as farol egyetlen csuszassal a 672-es fa?\n";
	cout << (elerheto_e("601", "672", graf, fak) ? "igen" : "nem") << endl;
	cout << (elerheto_e("601", "666", graf, fak) ? "igen" : "nem") << endl;




}

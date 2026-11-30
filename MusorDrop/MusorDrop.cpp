#include <iostream>
using namespace std;

enum Rarity{none_r, rare, super_rare, epic, legendary, mythic, immortal};
enum Weapon{none_w, Glock_18, USP_S, P2000, P250, Dual_Berettas, Five_SeveN,
			Tec_9, Desert_Eagle, R8_Revolver, MAC_10, MP9, MP7, MP5_SD,
			UMP_45, P90, PP_Bizon, AK_47, M4A4, M4A1_S, FAMAS, Galil_AR,
			AUG, SG553, AWP, SSG08, SCAR_20};

class Skin
{
	string skin_name;
	Weapon weapon_name;
	double price;
	Rarity rarity;
public:
	Skin() : skin_name("N/A"), weapon_name(none_w), price(0), rarity(none_r) {}
	Skin(string s, Weapon w, double p, Rarity r) : skin_name(s), weapon_name(w), price(p), rarity(r) {}
	void Print()
	{
		cout << price << "$" << endl;
		cout << "\t" << skin_name << " - "; switch (weapon_name)
		{
		case none_w: cout << "None"; break;
		case Glock_18: cout << "Glock-18"; break;
		case USP_S: cout << "USP-S"; break;
		case P2000: cout << "P2000"; break;
		case P250: cout << "P250"; break;
		case Dual_Berettas: cout << "Dual Berettas"; break;
		case Five_SeveN: cout << "Five-SeveN"; break;
		case Tec_9: cout << "Tec-9"; break;
		case Desert_Eagle: cout << "Desert Eagle"; break;
		case R8_Revolver: cout << "R8 Revolver"; break;
		case MAC_10: cout << "MAC-10"; break;
		case MP9: cout << "MP9"; break;
		case MP7: cout << "MP7"; break;
		case MP5_SD: cout << "MP5-SD"; break;
		case UMP_45: cout << "UMP-45"; break;
		case P90: cout << "P90"; break;
		case PP_Bizon: cout << "PP-Bizon"; break;
		case AK_47: cout << "AK-47"; break;
		case M4A4: cout << "M4A4"; break;
		case M4A1_S: cout << "M4A1-S"; break;
		case FAMAS: cout << "FAMAS"; break;
		case Galil_AR: cout << "Galil AR"; break;
		case AUG: cout << "AUG"; break;
		case SG553: cout << "SG 553"; break;
		case AWP: cout << "AWP"; break;
		case SSG08: cout << "SSG 08"; break;
		case SCAR_20: cout << "SCAR-20"; break;
		} cout << endl;
		cout << "\t"; switch (rarity)
		{
		case none_r: cout << "None"; break;
		case rare: cout << "Rare"; break;
		case super_rare: cout << "Super Rare"; break;
		case epic: cout << "Epic"; break;
		case legendary: cout << "Legendary"; break;
		case mythic: cout << "Mythic"; break;
		case immortal: cout << "Immortal"; break;
		} cout << endl;
		cout << "
	  ___________________________
     /                          /|
    /__________________________/ |

   |           [ o ]           | |
   |  Назва: Королівський      | |
   |  Рідкість: Легендарна     | |
   |  Ціна: 500 монет          | /
   |___________________________|/ "
	}
};

int main()
{
	Skin item1("Dracula_M4S4", AK_47, 2000, legendary);
	item1.Print();
}
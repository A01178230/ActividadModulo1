#include <iostream>
#include "knapsack_methods.hpp"
using namespace std;

static vector<Product> C1 = {
 {"P01","Chips Box",1,6},{"P02","Soda Crate",2,11},{"P03","Candy Bulk",3,16},
 {"P04","Water Pack",4,21},{"P05","Fruit Crate",5,26},{"P06","Ice Cream Bin",6,31},
 {"P07","BBQ Sauce Case",7,36},{"P08","Snack Variety",8,40},
 {"P09","Cleaning Supplies",9,45},{"P10","First-Aid Kits",10,50}
};
static vector<Product> C2 = {
 {"Q10","Assorted Gadgets",10,60},{"Q20","Party Drinks Pallet",20,100},
 {"Q30","Outdoor Grill",30,120},{"Q35","Mini Freezer",35,130},
 {"Q40","Tool Chest",40,135},{"Q45","Camp Bundle",45,140},{"Q50","Generator",50,150}
};

int main(){
    int W = 50;
    auto [vg, G] = solve_greedy(C2, W);
    auto [vd, D] = solve_dp(C2, W);
    auto [vb, B] = solve_bb(C2, W);

    cout << "Capacity W="<<W<<"\n";
    cout << "Greedy value: "<<vg<<" | items:"; for(auto&s:G)cout<<" "<<s; cout<<"\n";
    cout << "DP exact    : "<<vd<<" | items:"; for(auto&s:D)cout<<" "<<s; cout<<"\n";
    cout << "B&B exact   : "<<vb<<" | items:"; for(auto&s:B)cout<<" "<<s; cout<<"\n";
    return 0;
}

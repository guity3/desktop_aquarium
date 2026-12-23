// The round numbers from version 1.7, which the older rule tests were written for. Only used by test.cpp with -DAQ_TEST_NUMBERS.
#if AQ_PART==1
static const CoinSpec COINS[] = { {"Copper",1,1},{"Silver",3,3},{"Gold",5,5},{"Metallic Green",10,10},{"Metallic Red",15,15},{"Metallic Blue",20,20},{"Metallic Black",50,50},{"Metallic Rainbow",100,100},{"Diamond Gem",250,250},{"Black Diamond Gem",5000,5000},{"Rainbow Gem",20000,20000} };
#elif AQ_PART==2
static const Spec SPEC[] = {
 {"Guppy", 10, 0, 30, 30, 30/15., 0, 1, 80, 62, 4, "Small, cheerful, cheap"},
 {"Goldfish", 95, 1, 40, 40, 40/15., 0, 4, 92, 52, 8, "A dependable classic"},
 {"Tetra", 500, 2, 32, 32, 32/15., 0, 12, 96, 70, 12, "Tiny neon sign"},
 {"Clownfish", 1200, 3, 66, 66, 66/15., 0, 48, 116, 66, 20, "Never tells a joke"},
 {"Angelfish", 3100, 4, 120, 120, 120/15., 0, 168, 129, 46, 32, "Elegant, and knows it"},
 {"Tang", 13500, 5, 120, 120, 120/15., 0, 730, 144, 74, 48, "Always in a hurry"},
 {"Pufferfish", 25000, 6, 80, 80, 80/15., 0, 400, 156, 36, 0, "Round and worried"},
 {"Piranha", 76500, 7, 600, 600, 600/15., 0, 1500, 196, 64, 0, "Mind your fingers"},
 {"Arapaima Gigas", 666666, 8, 1000, 1000, 1000/15., 0, 8760, 280, 44, 0, "River royalty"},
 {"Sturgeon", 1e8, 9, 5000, 5000, 5000/15., 0, 80000, 396, 36, 0, "Older than your house"},
};
static const int TURTLE_MAX = 8, JELLY_MAX = 6;
#elif AQ_PART==3
static const int    TURTLE_COIN[] = {0, 1,2,3,4,5,6,7,8};
static const double TURTLE_EVERY  = 90;
static const double CLAM_PEARL[] = {0, 1000,4500,20000,90000,400000,1.8e6,8e6,3.5e7};
static const double JELLY_EVERY[] = {0, 120,90,60,45,30,20};
static const int    JELLY_UPTO[] = {0, 2,4,6,7,8,9};
#endif

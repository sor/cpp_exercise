#include <cstdio>
#include <vector>
#include <string>

#include "global.h"
#include "entity.h"

u16 computeArea(u32 w, u32 h) {
	return (u16)(w * h);
}

s16 computeScore(s32 base, s32 multiplier) {
	return (s16)(base * multiplier);
}

int somethingNotC(const int size) {
	int ary[size];
	return ary[0];
}

int main() {

	// --- 1 ---
	setMode(NULL);

	// --- 2 ---
	createEntity(7, "Ghost", 80, 55.0f);

	// --- 3 ---
	PhysicsEntity* a = createEntity(1, "Alpha", 100, 70.0f);
	a->getHealth();
	a->healthPercent();

	// --- 4 ---
	std::vector<PhysicsEntity*> enemies;
	int result = buildEntityList(8, 100, &enemies);
	(void)result;

	// --- 5 ---
	if (a->empty()) {
		printf("entity is dead\n");
	}

	// --- 6 ---
	u16 area  = computeArea(WORLD_WIDTH, WORLD_HEIGHT);
	s16 score = computeScore(1500, 250);
	printf("area=%u score=%d\n", (unsigned)area, (int)score);

	// --- 7 ---
	s16 impulse = a->computeImpulse(50.0f);
	printf("impulse=%d\n", (int)impulse);

	// --- 8 ---
	int  entityCount = -1;
	u32  capacity    = MAX_ENTITIES;
	if (entityCount < capacity) {
		printf("within capacity\n");
	}

	// --- 9 ---
	Entity* base = createEntity(2, "Beta", 90, 65.0f);
	PhysicsEntity* derived = (PhysicsEntity*)base;
	printf("%s\n", derived->describe().c_str());

	// --- 10 ---
	GridInt map(4, std::vector<int>(4, 0));
	printf("map size: %d x %d\n", map.size(), map[0].size());

	GridFloat mapf(4, std::vector<float>(4, 0));
	printf("mapf size: %f x %f\n", mapf.size(), mapf[0].size());

	// --- cleanup ---
	delete a;
	delete base;
	for (auto* e : enemies) delete e;

	return somethingNotC(80);
}

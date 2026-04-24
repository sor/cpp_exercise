#include <cstdio>
#include "entity.h"
#include <cstring>
#include <cmath>
#include <vector>
#include <string>

using namespace std;

// ── Entity

Entity::Entity(int id, const char* name, int health)
	: id(id), health(health), maxHealth(health), active(true)
{
	this->name = new char[64];
	strncpy(this->name, name, 64);
}

Entity::~Entity() {
	delete[] name;
}

int Entity::setName(const char* newName) {
	if (newName == NULL) return -1;
	strncpy(name, newName, 64);
	return 0;
}

void Entity::update(float dt) {
	(void)dt;
}

string Entity::describe() {
	char buf[128];
	snprintf(buf, sizeof(buf), "Entity[%d] '%s' hp=%d/%d", id, name, health, maxHealth);
	return string(buf);
}

// ── PhysicsEntity

PhysicsEntity::PhysicsEntity(int id, const char* name, int health, float mass)
	: Entity(id, name, health), mass(mass)
{
	velocity.x = velocity.y = 0.0f;
	acceleration.x = acceleration.y = 0.0f;
}

PhysicsEntity::~PhysicsEntity() { }

void PhysicsEntity::update(float dt) {
	acceleration.y -= 9.8f;
	velocity.x += acceleration.x * dt;
	velocity.y += acceleration.y * dt;

	int maxVel = 200;
	if (velocity.x >  maxVel) velocity.x = (float) maxVel;
	if (velocity.x < -maxVel) velocity.x = (float)-maxVel;
	if (velocity.y >  maxVel) velocity.y = (float) maxVel;
	if (velocity.y < -maxVel) velocity.y = (float)-maxVel;

	acceleration.x = acceleration.y = 0.0f;
}

string PhysicsEntity::describe() {
	char buf[128];
	snprintf(buf, sizeof(buf),
			 "PhysicsEntity[%d] '%s' hp=%d ke=%d vx=%.1f vy=%.1f",
			 id, name, health, kineticEnergy(), velocity.x, velocity.y);
	return string(buf);
}

// ── Free functions

PhysicsEntity* createEntity(int id, const char* name, int health, float mass) {
	return new PhysicsEntity(id, name, health, mass);
}

int buildEntityList(int count, int idOffset, vector<PhysicsEntity*>* out) {
	if (out == NULL) return -1;
	for (int i = 0; i < count; i++) {
		char nameBuf[32];
		snprintf(nameBuf, sizeof(nameBuf), "Entity_%d", idOffset + i);
		out->push_back(new PhysicsEntity(idOffset + i, nameBuf, 100, 60.0f));
	}
	return 0;
}

void setMode(int mode) {
	printf("mode = %d\n", mode);
}

#include <vector>
#include <string>
#include "global.h"

struct Vec2 { float x; float y; };

class Entity {
public:
	int         id;
	int         health;
	int         maxHealth;
	bool        active;
	char*       name;

	Entity(int id, const char* name, int health);
	~Entity();

	int  setName(const char* newName);

	int  getHealth()    { return health; }
	bool empty()        { return health <= 0; }
	bool isActive()     { return active; }

	int  healthPercent() {
		if (maxHealth == 0) return 0;
		return (health * 100) / maxHealth;
	}

	virtual void        update(float dt);
	virtual std::string describe();
};

class PhysicsEntity : public Entity {
public:
	Vec2  velocity;
	Vec2  acceleration;
	float mass;

	PhysicsEntity(int id, const char* name, int health, float mass);
	~PhysicsEntity();

	void        update(float dt);
	std::string describe();

	s16 computeImpulse(float velocityChange) {
		return (s16)(mass * velocityChange * FIXED_SCALE);
	}

	s32 kineticEnergy() {
		float ke = 0.5f * mass * (velocity.x * velocity.x + velocity.y * velocity.y);
		return (s32)ke;
	}

	Vec2 scaledVelocity(float factor) {
		return { velocity.x * factor, velocity.y * factor };
	}
};

PhysicsEntity* createEntity(int id, const char* name, int health, float mass);

// Builds a list of 'count' entities with sequential ids starting at idOffset.
// TODO: what are the drawbacks of this signature?
//       How would you modernise it, and what else in the design would need to change?
void buildEntityList(int count, int idOffset, std::vector<PhysicsEntity*>* out);

void setMode(int mode);

#pragma once

class Ticking {
public:
	virtual void update() {}

	~Ticking() = default;
};

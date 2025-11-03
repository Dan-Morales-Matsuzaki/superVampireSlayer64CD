#include <SFML/Graphics.hpp>
#include "GameEngine.h"
#include "Profiler.h"

int main() {
	PROFILE_FUNCTION();

  GameEngine g("Assets/assets.txt");
  g.run();
}

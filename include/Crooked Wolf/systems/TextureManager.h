#pragma once
#include <SFML/Graphics.hpp>
#include <unordered_map>
#include <string>
#include <unordered_set>

class TextureManager {
private:
   std::unordered_map<std::string, sf::Texture> textures;
   sf::Texture missingTexture;                        // Заглушка пропавших текстур.
   std::unordered_set<std::string> reportedMissing;   // Чтобы не спамить в консоль каждый кадр.

public:
   TextureManager();

   bool load(const std::string& key, const std::string& path);

   sf::Texture& get(const std::string& key);
};

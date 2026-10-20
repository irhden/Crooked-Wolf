#pragma once
#include <SFML/Graphics.hpp>
#include <unordered_map>
#include <string>

class TextureManager {
private:
   std::unordered_map<std::string, sf::Texture> textures;

public:
   bool load(const std::string& key, const std::string& path);

   sf::Texture& get(const std::string& key);
};

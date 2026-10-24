#include "Crooked Wolf/systems/TextureManager.h"

   bool TextureManager::load(const std::string& key, const std::string& path) {
      sf::Texture tex;
      if (!tex.loadFromFile("assets/textures/" + path)) return false;

      textures[key] = tex;
      return true;
   }

   sf::Texture& TextureManager::get(const std::string& key) {
      return textures.at(key);
   }

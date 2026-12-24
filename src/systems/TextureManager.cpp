#include "Crooked Wolf/systems/TextureManager.h"
#include <iostream>

TextureManager::TextureManager() {
   // Создание розово-чёрной шахматной картинки, для пропавших текстур:
   const int SIZE_IMG = 64;
   sf::Image img;
   img.create(SIZE_IMG, SIZE_IMG);

   for (unsigned int y = 0; y < SIZE_IMG; y++) {
      for (unsigned int x = 0; x < SIZE_IMG; x++) {
         if ((x / 8 + y / 8) % 2) {
            img.setPixel(x, y, sf::Color::Magenta);
         }
         else {
            img.setPixel(x, y, sf::Color::Black);
         }
      }
   }

   missingTexture.loadFromImage(img);
}

bool TextureManager::load(const std::string& key, const std::string& path) {
   const std::string fullPath = "assets/textures/" + path;
   sf::Texture tex;

   // Обработчик ошибки при загрузке текстуры:
   if (!tex.loadFromFile(fullPath)) {
      std::cerr << "\n[TextureManager] Warning: failed to load texture \"" << key
         << "\" from file: " << fullPath << "\n";
      return false;
   }

   textures[key] = std::move(tex);
   return true;
}

// Ищем текстуру по ключу. Нашли - отдаём её. Не нашли - один раз пишем ошибку
// в консоль и отдаём розово-чёрную заглушку, чтобы игра не упала.
sf::Texture& TextureManager::get(const std::string& key) {
   auto it = textures.find(key);
   if (it != textures.end())
      return it->second;

   // Сообщаем об ошибке только один раз на ключ:
   if (reportedMissing.insert(key).second) {
      std::cerr << "\n[TextureManager] Warning: texture \"" << key
         << "\" not found (not loaded or load failed). Using placeholder.\n";
   }

   return missingTexture;
}

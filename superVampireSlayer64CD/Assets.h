#pragma once

#include "Animation.h"
#include "Common.h"

class Assets
{
            std::map<std::string, sf::Texture> m_mapTextures;
            std::map<std::string, Animation>   m_mapAnimations;
            std::map<std::string, sf::Font>    m_mapFonts;

            void addTexture(const std::string &a_strTextureTypes, const std::string &a_strPath,
                          bool a_bSmooth = true);
            void addAnimation(const std::string & a_strAnimationName, const std::string & a_strTextureName, size_t a_nFrameCount, size_t a_nSpeed, bool a_bLoop);
            void addFont(const std::string  & a_strFontName, const std::string & a_strPath);

        public:
            Assets();

            void loadFromFile(const std::string & a_strPath);

            const sf::Texture &getTexture(const std::string & a_strTextureTypes) const;
            const Animation &getAnimation(const std::string & a_strAnimationTypes) const;
            const sf::Font &getFont(const std::string & a_strFontName) const;
};

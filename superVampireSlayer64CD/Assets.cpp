#include "Assets.h"
#include <cassert>

Assets::Assets() {};

void Assets::loadFromFile(const std::string & a_strPath)
{
    //std::ifstream file(a_strPath);
    //std::string asset;
    //while (file.good());

    std::ifstream stream(a_strPath);
    std::string line, word, type, asset;
    
    while (getline(stream, line))
    {
        if (line.empty() || line.size() == 1)
        {
            // Empty line, or 1 character. Skip.
            continue;
        }

        if (line[0] == '/' && line[1] == '/')
        {
            // Comment. Skip.
            continue;
        }

        std::stringstream ss(line);
        ss >> asset;

        if (asset == "Texture")
        {
            std::string name, path;
            ss >> name >> path;
            addTexture(name, path);
        }
        else if (asset == "Animation")
        {
            std::string name, texture;
            size_t frames, speed;
            bool loop;
            ss >> name >> texture >> frames >> speed >> loop;
            addAnimation(name, texture, frames, speed, loop);
        }
        else if (asset == "Font")
        {
            std::string name, path;
            ss >> name >> path;
            addFont(name, path);
        }
        else
        {
            std::cerr << "Unknown Asset Type: " << asset << std::endl;
        }
    }
}


//void Assets::loadFromFile(const std::string& a_strPath)
//{
//    std::ifstream file(a_strPath);
//    std::string asset;
//    while (file.good())
//    {
//        file >> asset;
//
//        if (asset == "Texture")
//        {
//            std::string name, path;
//            file >> name >> path;
//            addTexture(name, path);
//        }
//        else if (asset == "Animation")
//        {
//            std::string name, texture;
//            size_t frames, speed;
//            bool loop;
//            file >> name >> texture >> frames >> speed >> loop;
//            addAnimation(name, texture, frames, speed, loop);
//        }
//        else if (asset == "Font")
//        {
//            std::string name, path;
//            file >> name >> path;
//            addFont(name, path);
//        }
//        else
//        {
//            std::cerr << "Unknown Asset Type: " << asset << std::endl;
//        }
//    }
//}


void Assets::addTexture(const std::string & textureName, const std::string & a_strPath, bool a_bSmooth)
{
    m_mapTextures[textureName] = sf::Texture();

    if (!m_mapTextures[textureName].loadFromFile(a_strPath))
    {
        std::cerr << "Could not load texture file: " << a_strPath << std::endl;
        m_mapTextures.erase(textureName);
    }
    else
    {
        m_mapTextures[textureName].setSmooth(a_bSmooth);
        std::cout << "Loaded Texture: " << a_strPath << std::endl;
    }
}

const sf::Texture & Assets::getTexture(const std::string & textureName) const
{
    assert(m_mapTextures.find(textureName) != m_mapTextures.end());
    return m_mapTextures.at(textureName);
}

void Assets::addAnimation(const std::string & a_strAnimationName, const std::string & a_strTextureName, size_t a_nFrameCount, size_t a_nSpeed, bool a_bLoop)
{
    m_mapAnimations[a_strAnimationName] = Animation(a_strAnimationName, getTexture(a_strTextureName), a_nFrameCount, a_nSpeed, a_bLoop);
}

const Animation & Assets::getAnimation(const std::string & a_strAnimationName) const
{
    assert(m_mapAnimations.find(a_strAnimationName) != m_mapAnimations.end());
    return m_mapAnimations.at(a_strAnimationName);
}

void Assets::addFont(const std::string & a_strFontName, const std::string & a_strPath)
{
    m_mapFonts[a_strFontName] = sf::Font();
    if (!m_mapFonts[a_strFontName].loadFromFile(a_strPath))
    {
        std::cerr << "Could not load font file: " << a_strPath << std::endl;
        m_mapFonts.erase(a_strFontName);
    }
    else
    {
        std::cout << "Loaded Font:    " << a_strPath << std::endl;
    }
}

const sf::Font & Assets::getFont(const std::string & a_strFontName) const
{
    assert(m_mapFonts.find(a_strFontName) != m_mapFonts.end());
    return m_mapFonts.at(a_strFontName);
}

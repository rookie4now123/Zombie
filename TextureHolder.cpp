#include "TextureHolder.h"
// Include the "assert feature"
#include <assert.h>
TextureHolder *TextureHolder::m_s_Instance = nullptr;
TextureHolder::TextureHolder()
{
    assert(m_s_Instance == nullptr);
    m_s_Instance = this;
}

Texture& TextureHolder::GetTexture(string const &filename)
{
    auto &m = m_s_Instance->m_Textures;
    auto keyValuePair = m.find(filename);
    if (keyValuePair != m.end())
    {
        return keyValuePair->second;
    }
    else
    {
        auto &texture = m[filename];
        if (!texture.loadFromFile(filename))
        {
           throw std::runtime_error("Failed to load texture: " + filename);
        }
        return texture;
    }
}
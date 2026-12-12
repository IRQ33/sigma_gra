//
// Created by irq3 on 7.12.2026.
//
#pragma once
#include "SDL3/SDL.h"
#include <string>

inline SDL_Texture* loadTexture( std::string path, SDL_Renderer* renderer)
{
    SDL_Texture* newTexture = NULL;

    SDL_Surface* loadedSurface = SDL_LoadPNG( path.c_str() );
    if( loadedSurface == NULL )
    {
        printf( "Unable to load image %s! SDL_image Error: %s\n", path.c_str(), SDL_GetError() );
    }
    else
    {
        newTexture = SDL_CreateTextureFromSurface(renderer , loadedSurface );
        SDL_SetTextureScaleMode(newTexture,SDL_SCALEMODE_NEAREST);
        if( newTexture == NULL )
        {
            printf( "Unable to create texture from %s! SDL Error: %s\n", path.c_str(), SDL_GetError() );
        }

        SDL_DestroySurface(loadedSurface);
    }

    return newTexture;
}
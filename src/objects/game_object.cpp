//
// Created by irq3 on 7.12.2026.
//

#include "game_object.hpp"
#include "../game.hpp"
#include "../world/world.hpp"
#include "glm/common.hpp"

using glm::vec2;

bool contains(std::vector<NodeBase>& vector, vec2 pos);
float distance(vec2 v1, vec2 v2) ;

void game_object::basic_render(SDL_Renderer* renderer, const Camera &camera) const {
    auto pos_camera = camera.toRenderer();
    SDL_FRect f_rect = {this->pos.x-pos_camera.x,
        this->pos.y-pos_camera.y,this->width,this->height};
    const auto srcSet = Texture_atlas::atlas().getRect(textures.at(animationKey));
    SDL_RenderTexture(renderer,Texture_atlas::atlas().getTexture(),&srcSet,&f_rect);

    if (checked) {
        SDL_FRect outline = {this->pos.x - pos_camera.x,
            this->pos.y - pos_camera.y, this->width, this->height};

        Uint8 r, g, b, a;
        SDL_GetRenderDrawColor(renderer, &r, &g, &b, &a);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderRect(renderer, &outline);

        SDL_FRect inner = {outline.x + 1, outline.y + 1, outline.w - 2, outline.h - 2};
        SDL_RenderRect(renderer, &inner);

        SDL_SetRenderDrawColor(renderer, r, g, b, a);
    }
}
bool game_object::isDead() const {
    return health<=0;
}
//works shitty but works, TODO: update it later
std::vector<NodeBase> game_object::searchWay(NodeBase startNode, NodeBase goalNode, World& world) {
    const float ts = static_cast<float>(Chunk::TILE_SIZE);
    startNode.pos = glm::floor(startNode.pos / ts) * ts;
    goalNode.pos  = glm::floor(goalNode.pos / ts) * ts;

    if (cannotGo.contains(world.getTile(goalNode.pos))) {
        health = 0;
        return {};
    }
    std::vector toSearch{startNode};
    std::vector<NodeBase> processed{};

    while (!toSearch.empty()) {
        if (processed.size()>2000) {
            return {};
        }
        auto current = toSearch.at(0);
        int i =0;
        for (int j=0;j<toSearch.size();j++) {
            auto search = toSearch.at(j);
            if (search.getF()<current.getF() || search.getF()==current.getF() && search.h<current.h) {
                current = search;
                i = j;
            }

        }

        processed.push_back(current);
        toSearch.erase(toSearch.begin()+i);
        if (current.pos==goalNode.pos) {
            std::vector<NodeBase> final;
            auto node = current;
            while (node.pos!=startNode.pos) {
                final.push_back(node);
                node = processed.at(node.parentIndex);
            }
             std::reverse(final.begin(),final.end());
            return final;
        }

        //Neighbors idk for now how to add diagonally
        std::vector posses {
            vec2{0,Chunk::TILE_SIZE},vec2{0,-Chunk::TILE_SIZE},
            vec2{Chunk::TILE_SIZE,0}, vec2{-Chunk::TILE_SIZE,0}
        };

        for (vec2 pos : posses) {
            auto dpos = current.pos+pos;
            auto tile = world.getTile(dpos);
            if (!cannotGo.contains(tile) && !contains(processed,dpos)) {
                auto cost = distance(current.pos,dpos);
                auto id = static_cast<int>(processed.size())-1;
                auto neighbor = NodeBase{dpos,id,distance(dpos,goalNode.pos),current.g+cost};

                if (!contains(toSearch,neighbor.pos)) {
                    toSearch.emplace_back(dpos,id,distance(dpos,goalNode.pos),current.g+cost);
                }else{
                    for (NodeBase& base: toSearch) {
                        if (base.pos==neighbor.pos && neighbor.g<base.g) {
                            base.g = neighbor.g;
                            base.parentIndex = id;
                        }
                    }
                }

            }

        }
    }
    return{};
}
bool contains(std::vector<NodeBase>& vector, vec2 pos) {
    for (NodeBase& v : vector) {
        if (v.pos==pos) {
            return true;
        }
    }
    return false;
}

float distance(const vec2 v1, const vec2 v2) {
    return std::abs(v1.x-v2.x)+ std::abs(v1.y-v2.y);
}


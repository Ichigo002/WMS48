#ifndef SCENE_MANAGER_H
#define SCENE_MANAGER_H

#include "graphics/Graphics.h"
#include "Scene.h"
#include <vector>

class SceneManager
{
public:
    SceneManager();
    ~SceneManager();

    static SceneManager* instance;

    void pushNewScene(Scene *s);

    void switchScene(int newId);


    Scene* getCurrentScene();
    int getCurrentSceneID();

    void setup();
    void update(float deltaTime);
    void draw(Graphics& g);
    
    void onCommandScene(const uint8_t* data, size_t n);

private:
    Scene* current;
    bool clear_scene;

    std::vector<Scene*> scene_list;

};




#endif
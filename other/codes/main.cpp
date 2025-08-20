#include <SFML/Audio.hpp>
#include<bits/stdc++.h>
#include <SFML/Graphics.hpp>
using namespace sf;
using namespace std;
int main()
{
    const unsigned int width=800;
    const unsigned int height=800;
    RenderWindow window(VideoMode({width,height}),"First SFML");
    
    Texture texture;
    if(!texture.loadFromFile("shivraj.jpeg"))
    {
        cout<<"Problem in image";
        return -1;
    }
    
    
    Texture background;
    if(!background.loadFromFile("background.jpg"))
    {
        cout<<"Problem in background";
        return -1;
    }
    
    
    Sprite sbackground(background);
    FloatRect backgroundbound=sbackground.getLocalBounds();
    sbackground.setScale({width/backgroundbound.size.x,height/backgroundbound.size.y});
    
    Sprite sprite(texture);
    
    
    float scalefactor = 0.50f;
    sprite.setScale({scalefactor,scalefactor});
    FloatRect spriteBounds=sprite.getLocalBounds();
    sprite.setPosition({(width-spriteBounds.size.x*(0.5f))/2,(height-spriteBounds.size.y*(0.5f))/2});


    Font font;
    if(!font.openFromFile("arial.ttf"))
    {
        std::cerr << "Error: Failed to load font!" << std::endl;
        return -1;
    }

    Text text(font,"Hello , I am Shivrajsinh Vala",50);

    FloatRect textBound=text.getLocalBounds();
    text.setPosition({(width-textBound.size.x)/2,(height-textBound.size.y)-100});


    Music music;
    if(!music.openFromFile("song.mp3"))
    {
        cout<<"Problem in Music"<< endl;
    }

    music.play();

    while(window.isOpen())
    {
        while(std::optional<sf::Event> event = window.pollEvent())
        {
            if(event->is<sf::Event::Closed>())
                window.close();

            if(event->is<Event::KeyPressed>())
            {
                cout<<"key was pressed";
            }
        }

        window.clear();
        window.draw(sbackground);
        window.draw(sprite);
        window.draw(text);
        window.display();
    }
}
#include <SFML/Audio.hpp>
#include<bits/stdc++.h>
#include <SFML/Graphics.hpp>
using namespace sf;
using namespace std;

int main()
{

    srand(time(0));
    float r,g,b;
    r=57;
    g=34;
    b=39;
    const unsigned int width=1920;
    const unsigned int height=1080;
    RenderWindow window(VideoMode({width,height}),"first sfml");

    CircleShape circle(50,4);
    circle.setOrigin({50,50});
    FloatRect circlebounds=circle.getLocalBounds();
    circle.setFillColor(Color::Red);
    circle.setPosition({(window.getSize().x)/2.0f,(window.getSize().y)/2.0f});
    
    float speedx=static_cast<float>(rand())/RAND_MAX/20.0f;
    float speedy=static_cast<float>(rand())/RAND_MAX/20.0f;
    
    while(window.isOpen())
    {
        while(auto event = window.pollEvent())
        {
            if(event->is<Event::Closed>())
            {
                window.close();
            }
            if(event->is<Event::KeyPressed>())
            {
                auto keyevent=event->getIf<Event::KeyPressed>();
                cout<<"Key was pressed"<< static_cast<int>(keyevent->code) <<endl;
            }
        }
            
         if(circle.getPosition().x>=window.getSize().x-circlebounds.size.x)
            {
                r+=rand();
                g+=rand();
                b+=rand();
                circle.setFillColor(Color(r,g,b));
                speedx*=-1.0f;
            }

            if(circle.getPosition().y>=window.getSize().y-circlebounds.size.y)
            {
                r+=rand();
                g+=rand();
                b+=rand();
                circle.setFillColor(Color(r,g,b));
                speedy*=-1.0f;
            }

            if(circle.getPosition().x<=0.0f)
            {
                r+=rand();
                g+=rand();
                b+=rand();
                circle.setFillColor(Color(r,g,b));
                speedx*=-1.0f;
            }

            if(circle.getPosition().y<=0.0f)
            {
                r+=rand();
                g+=rand();
                b+=rand();
                circle.setFillColor(Color(r,g,b));
                speedy*=-1.0f;
            }

            circle.setPosition({circle.getPosition().x + speedx,circle.getPosition().y+speedy});
            window.clear();
            circle.rotate(Angle(degrees(0.1f)));
            r+=0.05;
            g+=0.05;
            b+=0.05;
            circle.setFillColor(Color(r,g,b));
            window.draw(circle);
            window.display();
    }
}
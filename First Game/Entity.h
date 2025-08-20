#include "Components.h"
#include <memory>
#include <string>
using namespace std;
class Entity
{
    friend class EntityManager;

    bool        m_active    = true;
    size_t      m_id        = 0;
    std::string m_tag       = "default";
    

    Entity(const size_t id, const std:: string & tag);

    public:

    bool        killed      = false;
    
        shared_ptr<CTransform>  cTransform;
        shared_ptr<CShape>  cShape;
        shared_ptr<CCollision>  cCollision;
        shared_ptr<CInput>  cInput;
        shared_ptr<CScore>  cScore;
        shared_ptr<CLifespan>  cLifespan;


        bool isAlive() const;
        const string & tag () const;
        const size_t id() const;
        void destroy();
};
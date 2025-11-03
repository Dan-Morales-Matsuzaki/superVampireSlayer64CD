#pragma once

#include "Components.h"

#include <tuple>
#include <string>

class EntityManager;

typedef std::tuple<
    CompTransform,
    CompLifeSpan,
    CompInput,
    CompBoundingBox,
    CompAnimation,
    CompGravity,
    CompState,
    CompDraggable
>  ComponentsTuple;

class Entity
{
    friend class EntityManager;

        bool            m_bIsActive = true;
        std::string     m_strTag = "default";
        size_t          m_nID = 0;
        ComponentsTuple m_components;

        // Constructor is private se we can never create
        // entities outside the EntityManager which has friend access
        Entity(const size_t & a_nID, const std::string & a_strTag);

    public:
        void                destroy();
        size_t              getID() const;
        bool                isActive() const;
        const std::string & getTag() const;

        template<typename T>
        bool hasComponent() const
        {
            return getComponent<T>().has;
        }

        template<typename T, typename... TArgs>
        T &addComponents(TArgs &&...mArgs)
        {
            auto &component = getComponent<T>();
            component = T(std::forward<TArgs>(mArgs)...);
            component.has = true;
            return component;
        }

        template<typename T>
        T &getComponent()
        {
            return std::get<T>(m_components);
        }

        template<typename T>
        const T &getComponent() const
        {
            return std::get<T>(m_components);
        }


        template<typename T>
        void removeComponent()
        {
            getComponent<T>() = T();
        }
};

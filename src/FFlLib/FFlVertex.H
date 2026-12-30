// SPDX-FileCopyrightText: 2023 SAP SE
//
// SPDX-License-Identifier: Apache-2.0
//
// This file is part of FEDEM - https://openfedem.org
////////////////////////////////////////////////////////////////////////////////

/*!
  \file FFlVertex.H
  \brief Class representing a spatial point in a FE model.
*/

#ifndef FFL_VERTEX_H
#define FFL_VERTEX_H

#include "FFaLib/FFaAlgebra/FFaVec3.H"
#ifdef FT_USE_MEMPOOL
#include "FFaLib/FFaPatterns/FFaMemPool.H"
#endif

#ifdef FF_NAMESPACE
namespace FF_NAMESPACE {
#endif

class FFlNode;


/*!
  \brief Class representing a spatial point in a FE model.
  \details This class inherits the class FaVec3 holding he actual coordinates.
  In addition, this class adds reference counting and a vertex identifier,
  as well as a pointer to the actual FE node using it, if any.
*/

class FFlVertex : public FaVec3
{
  //! Data type used for reference counting
  using Count_t = unsigned short int;

public:
  //! \brief Default constructor.
  FFlVertex(double x = 0.0, double y = 0.0, double z = 0.0);
  //! \brief Copy constructor.
  FFlVertex(const FFlVertex& v);
  //! \brief Overloaded copy constructor.
  FFlVertex(const FaVec3& v);

  //! \brief Deleted assignment operator.
  FFlVertex& operator=(const FFlVertex&) = delete;

  //! \brief Returns #myNode for this vertex, if any.
  FFlNode* getNode() const { return myNode; }
  //! \brief Assigns #myNode for this vertex.
  void setNode(FFlNode* node) { myNode = node; }

  //! \brief Increments the reference counter.
  Count_t ref();
  //! \brief Decrements the reference counter and deletes \a *this if zero.
  Count_t unRef();

  //! \brief Returns the #myRunningID of this vertex.
  int getRunningID() const { return myRunningID; }
  //! \brief Assigns the #myRunningID for this vertex.
  void setRunningID(int ID) { myRunningID = ID; }

private:
  Count_t  myRefCount;  //!< Number of references/pointers to this instance
  int      myRunningID; //!< Vertex ID used for positioning in a container
  FFlNode* myNode;      //!< The FE node using \a *this as its position

#ifdef FT_USE_MEMPOOL
  FFA_MAKE_MEMPOOL;
#endif
};

#ifdef FF_NAMESPACE
} // namespace
#endif
#endif

// SPDX-FileCopyrightText: 2023 SAP SE
//
// SPDX-License-Identifier: Apache-2.0
//
// This file is part of FEDEM - https://openfedem.org
////////////////////////////////////////////////////////////////////////////////

/*!
  \file FFlVertex.C
  \brief Class representing a spatial point in a FE model.
*/

#include "FFlLib/FFlVertex.H"
#include "FFlLib/FFlFEParts/FFlNode.H"
#include <limits>

#ifdef FF_NAMESPACE
namespace FF_NAMESPACE {
#endif


FFlVertex::FFlVertex(double x, double y, double z) : FaVec3(x,y,z)
{
  myRunningID = myRefCount = 0;
  myNode = NULL;
}


FFlVertex::FFlVertex(const FaVec3& v) : FaVec3(v)
{
  myRunningID = myRefCount = 0;
  myNode = NULL;
}


FFlVertex::FFlVertex(const FFlVertex& v) : FaVec3(v)
{
  // create a new object based on the original - no multi-instancing
  myRunningID = myRefCount = 0;
  myNode = NULL;
}


FFlVertex::Count_t FFlVertex::ref()
{
  if (myRefCount < std::numeric_limits<FFlVertex::Count_t>::max())
    return ++myRefCount;

  // Highly unlikely, but just in case
  std::cout <<"  ** FFlVertex::ref(): Too many references (> "
            << std::numeric_limits<FFlVertex::Count_t>::max()
            <<") to Vertex "<< myRunningID;
  if (myNode) std::cout <<" (FE node "<< myNode->getID() <<")";
  std::cout << std::endl;
  return 0;
}


FFlVertex::Count_t FFlVertex::unRef()
{
  if (--myRefCount > 0)
    return myRefCount;

  delete this;
  return 0;
}

#ifdef FF_NAMESPACE
} // namespace
#endif

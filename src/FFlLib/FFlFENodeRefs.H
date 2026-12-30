// SPDX-FileCopyrightText: 2023 SAP SE
//
// SPDX-License-Identifier: Apache-2.0
//
// This file is part of FEDEM - https://openfedem.org
////////////////////////////////////////////////////////////////////////////////

/*!
  \file FFlFENodeRefs.H
  \brief Base class holding the FE node references for an element.
*/

#ifndef FFL_FE_NODE_REFS_H
#define FFL_FE_NODE_REFS_H

#include "FFlLib/FFlReference.H"
#include "FFlLib/FFlFEParts/FFlNode.H"

class FFlFEElementTopSpec;
class FFaCheckSum;

#ifdef FF_NAMESPACE
namespace FF_NAMESPACE {
#endif

using NodeRef   = FFlReference<FFlNode>;   //!< Type alias for node reference
using NodeVec   = std::vector<NodeRef>;    //!< Type alias for node container
using NodeCIter = NodeVec::const_iterator; //!< Type alias for node iterators


/*!
  \brief Base class holding the FE node references for an element.
*/

class FFlFENodeRefs
{
protected:
  //! \brief Default constructor.
  FFlFENodeRefs() { mySize = 0.0; }
  //! \brief Copy constructor.
  FFlFENodeRefs(const FFlFENodeRefs& obj);
  //! \brief Deleted assignment operator.
  FFlFENodeRefs& operator=(const FFlFENodeRefs&) = delete;

public:
  //! \brief Empty destructor.
  virtual ~FFlFENodeRefs() {}

  //! \brief Returns the node for a given topological position.
  FFlNode* getNode(const int topologicalPos) const;
  //! \brief Returns the node ID for a given topological position.
  int getNodeID(const int topologicalPos) const;
  //! \brief Returns the topological position of a given node ID.
  int getTopPos(const int nodeID) const;

  //! \brief Returns the face index defined by two nodes.
  short int getFaceNum(int node1, int node2) const;

  //! \brief Returns the number nodes on an element face.
  int getFaceSize(short int face = 1) const;

  //! \brief Returns the nodes connected to a given face of the element.
  bool getFaceNodes(std::vector<FFlNode*>& nodes, short int face = 1,
                    bool switchNormal = false) const;

  //! \brief Calculates the face normals for shell and volume elements.
  virtual bool getFaceNormals(std::vector<FaVec3>&, short int = 1,
			      bool = false) const { return false; }

  //! \brief Assigns the node for a given topological position.
  virtual bool setNode(const int topologicalPos, FFlNode* nodeRef);
  //! \brief Assigns the node for a given topological position.
  virtual bool setNode(const int topologicalPos, int nodeRef);
  //! \brief Assigns all nodes for this element.
  virtual bool setNodes(const std::vector<int>& nodeRefs,
                        size_t offset = 0, bool = false);
  //! \brief Assigns all nodes for this element.
  virtual bool setNodes(const std::vector<FFlNode*>& nodeRefs,
                        size_t offset = 0, bool = false);

  //! \brief Resolves the node IDs to FFlNode pointers after reading a file.
  bool resolveNodeRefs(const std::vector<FFlNode*>& possibleReferences,
		       bool suppressErrmsg = false);

  //! \brief Returns the const start iterator of the #myNodes container.
  NodeCIter nodesBegin() const { return myNodes.begin(); }
  //! \brief Returns the const end iterator of the #myNodes container.
  NodeCIter nodesEnd()   const { return myNodes.end(); }
  //! \brief Returns the number of element nodes.
  int getNodeCount() const { return myNodes.size(); }

  //! \brief Returns an array of all element nodes.
  size_t getNodes(std::vector<FFlNode*>& nodeRefs) const;

  //! \brief Returns the geometric center of the element nodes.
  FaVec3 getNodeCenter() const;
  //! \brief calculates and returns the characteristic element size, #mySize.
  double getSize() const;

  //! \brief Returns the topological specification of the element.
  virtual FFlFEElementTopSpec* getFEElementTopSpec() const = 0;

  //! \brief Returns the nodal coordinates for this element.
  virtual int getNodalCoor(double* X, double* Y, double* Z) const;

private:
  //! \brief Allocates the #myNodes container.
  void initNodeVector() const;

protected:
  //! \brief Adds the node IDs to the checksum value.
  void checksum(FFaCheckSum* cs) const;

  mutable NodeVec myNodes; //!< Container for references to element nodes

private:
  mutable double mySize; //!< Cached element size
};

#ifdef FF_NAMESPACE
} // namespace
#endif
#endif

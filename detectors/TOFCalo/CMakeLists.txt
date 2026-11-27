# Create a library called "libTOFCalo"

set(INCLUDE_DIRECTORIES
 ${BASE_INCLUDE_DIRECTORIES}
 ${CMAKE_SOURCE_DIR}/base
 ${CMAKE_SOURCE_DIR}/base/data
 ${CMAKE_SOURCE_DIR}/detectors/TOFCalo
)

Set(SYSTEM_INCLUDE_DIRECTORIES
 ${ROOT_INCLUDE_DIR} 
)

include_directories(${INCLUDE_DIRECTORIES})
Include_Directories(SYSTEM ${SYSTEM_INCLUDE_DIRECTORIES})

set(LINK_DIRECTORIES
 ${ROOT_LIBRARY_DIR}
 ${FAIRROOT_LIBRARY_DIR}
 ${Boost_LIBRARY_DIRS}
)
 
link_directories(${LINK_DIRECTORIES})

# List of source files
set(SRCS
 BmnTOFCalo.cxx
 BmnTOFCaloPoint.cxx
 BmnTOFCaloContFact.cxx
 BmnTOFCaloGeo.cxx
 BmnTOFCaloGeoPar.cxx
 BmnTOFCaloHit.cxx
 BmnTOFCaloHitProducer.cxx
)

Set(HEADERS)
Set(LINKDEF TOFCaloLinkDef.h)
Set(LIBRARY_NAME TOFCalo)
Set(DEPENDENCIES BmnBase GeoBase Base Core)

GENERATE_LIBRARY()

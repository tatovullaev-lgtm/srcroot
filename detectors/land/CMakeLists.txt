# Create a library called "libR3BCal" which includes the source files given in
# the array .
# The extension is already found.  Any number of sources could be listed here.

Set(SYSTEM_INCLUDE_DIRECTORIES
${SYSTEM_INCLUDE_DIRECTORIES}
${BASE_INCLUDE_DIRECTORIES}
${FAIRROOT_INCLUDE_DIR}        
${FairRoot_INCLUDE_DIRS}       
)

set(INCLUDE_DIRECTORIES
# 1. Локальные папки самого детектора LAND и калибровок
${CMAKE_CURRENT_SOURCE_DIR}
${CMAKE_CURRENT_SOURCE_DIR}/calibration

# 2. Системные пути FairRoot (СЮДА ДОБАВЛЯЕМ ЭТИ СТРОКИ)
${FAIRROOT_INCLUDE_DIR}
${FairRoot_INCLUDE_DIRS}

# 2. Базовые системные папки BmnRoot (заменяют r3bbase и корень r3bdata)
${CMAKE_SOURCE_DIR}/base
${CMAKE_SOURCE_DIR}/base/data
${CMAKE_SOURCE_DIR}/base/raw
${CMAKE_SOURCE_DIR}/base/header
${CMAKE_SOURCE_DIR}/base/math
${CMAKE_SOURCE_DIR}/decoder

# 3. Аналоги подсистем BM@N (заменяют r3bdata/dchData, r3bdata/tofData, los, tcal)
${CMAKE_SOURCE_DIR}/detectors/dch
${CMAKE_SOURCE_DIR}/detectors/tof
${CMAKE_SOURCE_DIR}/detectors/tof1
${CMAKE_SOURCE_DIR}/detectors/tofcal
${CMAKE_SOURCE_DIR}/detectors/land
${CMAKE_SOURCE_DIR}/detectors/gem
${CMAKE_SOURCE_DIR}/detectors/silicon
)

include_directories( ${INCLUDE_DIRECTORIES})
include_directories(SYSTEM ${SYSTEM_INCLUDE_DIRECTORIES})

set(LINK_DIRECTORIES
${ROOT_LIBRARY_DIR}
${FAIRROOT_LIBRARY_DIR}
)

link_directories( ${LINK_DIRECTORIES})

set(SRCS
R3BLand.cxx
R3BNeulandMappedData.cxx 
R3BTCalPar.cxx  
R3BTCalModulePar.cxx   
R3BTCalEngine.cxx      
R3BNeulandCalData.cxx 
R3BGeoLand.cxx
R3BLandFirstHits.cxx
R3BNeutronTrack.cxx 
R3BLandDigi.cxx
R3BLandPoint.cxx
R3BGeoLandPar.cxx
R3BLandContFact.cxx
R3BLandDigitizer.cxx
R3BLandDigitizerQA.cxx
R3BNeutronTracker.cxx
R3BLandDigiPar.cxx
R3BNeuLandCluster.cxx
R3BNeuLandClusterFinder.cxx
R3BNeutronCalibr2D.cxx
R3BPrimPart.cxx
R3BNeutronTracker2D.cxx
R3BNeutHit.cxx
R3BLandFirstHits.cxx
calibration/R3BNeulandMappedHist.cxx
calibration/R3BNeulandMapped2CalPar.cxx
calibration/R3BNeulandMapped2Cal.cxx
calibration/R3BNeulandHitHist.cxx
#calibration/R3BNeulandCalTest.cxx
calibration/R3BNeulandHitPar.cxx
calibration/R3BNeulandCal2HitPar.cxx
calibration/R3BLandCosmic1LSQR.cxx
calibration/R3BLandCosmic1Util.cxx
calibration/R3BNeulandParFact.cxx
calibration/R3BNeulandCal2Hit.cxx
calibration/R3BNeulandHitModulePar.cxx
calibration/R3BNeulandMapped2QCalPar.cxx
calibration/R3BNeulandQCalPar.cxx
calibration/R3BNeulandHitFiller.cxx
calibration/R3BNeulandQCalFiller.cxx
)

# fill list of header files from list of source files
# by exchanging the file extension
CHANGE_FILE_EXTENSION(*.cxx *.h HEADERS "${SRCS}")

#Set(LINKDEF LandLinkDef.h)
set(LINKDEF ${CMAKE_CURRENT_SOURCE_DIR}/LandLinkDef.h)

Set(LIBRARY_NAME R3BLand)
#Set(DEPENDENCIES
#    R3Bbase R3BData R3BPassive R3BTCal)

Set(DEPENDENCIES BmnBase Base Dch TOF TOF1 Core RIO)


GENERATE_LIBRARY()


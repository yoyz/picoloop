#include "AudioDriverRTAudio.h"



AudioDriver::AudioDriver()
{
  //bufferFrames = BUFFER_FRAME;
  bufferFrames = DEFAULTSAMPLES;
  //bufferFrames = 32;

  // this could be override because now it is chooseable  by
  rtAudioOutputParams.deviceId=dac.getDefaultOutputDevice();
  rtAudioOutputParams.firstChannel=0;
  rtAudioOutputParams.nChannels=2;

//  rtAudioStreamOptions.flags  = RTAUDIO_MINIMIZE_LATENCY | RTAUDIO_SCHEDULE_REALTIME ;
  //rtAudioStreamOptions.flags  | = RTAUDIO_SCHEDULE_REALTIME;
 
  //rtAudioStreamOptions.flags  = RTAUDIO_HOG_DEVICE;
  //rtAudioStreamOptions.flags |= RTAUDIO_SCHEDULE_REALTIME;
}

void AudioDriver::setAudioOutput(int deviceNumber)
{
  if (deviceNumber >= 0 &&
      deviceNumber <= this->getNumberOfAudioOutputDevice())
    //rtAudioOutputParams.deviceId=deviceNumber;
    rtAudioOutputParams.deviceId = getDeviceIdByIndex(deviceNumber);
  else   
    rtAudioOutputParams.deviceId=dac.getDefaultOutputDevice();
}

int AudioDriver::startAudio()
{
  RtAudioErrorType rt = dac.startStream();
  if (rt != RTAUDIO_NO_ERROR)
    std::cerr << "startStream: " << dac.getErrorText() << "\n";
  return rt;
}

int AudioDriver::stopAudio()
{
  dac.stopStream();
  return 0;
}

char * AudioDriver::getAudioOutputName(int deviceNumber)
{
  static char audioOutputName[128];
  RtAudio::DeviceInfo rtdi;
  //rtdi=dac.getDeviceInfo(deviceNumber);                      // obsolete in RtAudio 6.0
  rtdi = dac.getDeviceInfo(getDeviceIdByIndex(deviceNumber));  // Required in RtAudio 6.0
  strcpy(audioOutputName,rtdi.name.c_str());
  //printf("****%s*****\n",rtdi.name.c_str());
  return audioOutputName;
}

int AudioDriver::getNumberOfAudioOutputDevice()
{
  // dac.getDeviceCount() return count+1
  return dac.getDeviceCount() - 1;
}

int AudioDriver::openAudio()
{

  int FORMAT=RTAUDIO_SINT16;
  //  int bufferFrames = 512;
  //double *data = (double *) calloc( channels, sizeof( double ) );

    if ( dac.getDeviceCount() < 1 ) 
      {
	std::cout << "\nNo audio devices found!\n";
	exit( 1 );
      }
    else
      {
	std::cout << "\nOpening audio devices\n";
	//try {
	RtAudioErrorType rt =   dac.openStream( &rtAudioOutputParams, 
			  NULL, 
			  FORMAT, 
			  DEFAULTFREQ, 
			  &bufferFrames, 
			  internal_callback,
			  //&this->callback,
			  (void *)userdata,
			  &rtAudioStreamOptions); //, Commenting out last parameter not needed since RtAudio 6.0
			                          // NULL);
	if ( rt != RTAUDIO_NO_ERROR )
	  {
           // getErrorText() replaces RtAudioError::printMessage()
	    std::cerr << "RtAudio error " << rt << ": " << dac.getErrorText() << std::endl;
	    exit( 1 );
	  }
      }
    return(0);
}



int AudioDriver::closeAudio()
{
  //#ifdef OPENDINGUX
  dac.closeStream();  
  //SDL_CloseAudio();
  //#endif
  //SDL_CloseAudio();
  //  SDL_QuitSubSystem(SDL_INIT_AUDIO);
  return 0;
}


unsigned int AudioDriver::getDeviceIdByIndex(int index)
{
  std::vector<unsigned int> ids = dac.getDeviceIds();
  if (index >= 0 && index < (int)ids.size())
    return ids[index];
  return dac.getDefaultOutputDevice();
}

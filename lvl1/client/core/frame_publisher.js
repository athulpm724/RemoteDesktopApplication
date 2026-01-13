const stream_frame = require("../transport/ws");
const encode_frame = require("./encoder");
const native=require('../native/build/Release/capture.node')

async function start_output_stream(ip,interval){

    setInterval(()=>
        send_frame(ip)
    ,interval)

}

async function send_frame(ip){
    console.log(`sending frame data TO: ${ip}`)
    // get frame
    const frame=await capture();
    console.log(
    'FRAME OK:',
    Buffer.isBuffer(frame),
    frame.length
    );
    // encode
    const encoded_frame=await encode_frame(frame);
    // send
    stream_frame(ip,encoded_frame)
}

async function capture(){
    try{
        return native.capture()
    }
    catch(error){
        console.log('ERROR RUNNING NATIVE ADDON: ',error)
    }
}

module.exports=start_output_stream
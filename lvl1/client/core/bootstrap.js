const implement_event = require("./event_consumer")
const start_output_stream = require("./frame_publisher")

function bootstrap(){

    const interval=1000;
    const ip='192.168.1.1';

    /* *********************************
    OUTPUT
    ***********************************/ 
    start_output_stream(ip,interval)

    /* *********************************
    INPUT
    ***********************************/ 
    implement_event(interval)

}

module.exports=bootstrap
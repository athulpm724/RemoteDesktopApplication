
async function implement_event(interval){
    setInterval(()=>console.log('implementing event'),interval)
}

module.exports=implement_event;
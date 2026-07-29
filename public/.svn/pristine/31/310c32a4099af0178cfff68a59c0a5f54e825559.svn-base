$(document).ready(function() {
  $("#heading").html("My third search engine");
  $("#query").keyup(function() {
    var query = $("#query").val();
    console.log(query);
    var host = window.location.hostname;
    var port = window.location.port;
    var url = "http://" + host + ":" + port + "/?q=" + query;
    $.get(url, function(result) {
      $("#result").html("Result: " + result);
    })
  })
})
// Raw JavaScript from the beginning, to see how cumbersome it is.
// setTimeout(myFunction, 0);
// function myFunction() {
//   document.getElementById("heading").innerHTML = "My second search engine";
// }
